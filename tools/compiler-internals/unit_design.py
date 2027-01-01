"""Design of the original's translation units from cmake/function-visibility.txt plus the image evidence.

usage:   unit_design.py DATA_DIR        (run from inside the repository)

Inputs:  cmake/function-visibility.txt and the *.func.hpp resolvers of origin/main (name -> address), and in DATA_DIR
         unit-map.tsv and pairs.tsv as written by unit_map.py and unit_evidence.py on branch research/unit-map (every
         game function and every call pair of the original image).
Output:  in DATA_DIR unit-design.tsv (one row per proposed unit) and unit-design-functions.tsv (every function with
         its unit, H = header function), and a printed summary. See translation-units-design.md.
"""
import collections
import csv
import re
import subprocess
import sys

REPO = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()
D = sys.argv[1].rstrip('/\\')


def git(*a):
    return subprocess.run(['git', '-C', REPO] + list(a), capture_output=True, text=True, encoding='utf-8',
                          errors='replace').stdout


# ---- every game function, in address order
funcs = []
for r in csv.DictReader(open(D + r'\unit-map.tsv', encoding='utf-8'), delimiter='\t'):
    funcs.append(dict(a=int(r['address'], 16), name=r['name'], cls=r['class'].replace('OpenSHC::', ''),
                      size=int(r['size']), span=int(r['proven_span'] or 0)))
funcs.sort(key=lambda f: f['a'])
# Functions defined in headers (inline): the first object that uses one emits it as a COMDAT in front of its own
# code and the linker keeps that copy, so their address says nothing about their unit, and a call to one is neither
# unit-mate nor boundary evidence. Known so far: the five functions the image starts with (their bodies are inlined
# in 13-21 units) and the getter in front of the Buildings unit (main, PR #536). See translation-units-design.md.
HEADER = {0x401000, 0x401040, 0x401060, 0x401090, 0x4010B0, 0x4092C0, 0x409330}
hdr_names = {f['a']: f['name'] for f in funcs if f['a'] in HEADER}
funcs = [f for f in funcs if f['a'] not in HEADER]
header_funcs = sorted(HEADER)
idx = {f['a']: i for i, f in enumerate(funcs)}
N = len(funcs)

# ---- name -> address from the resolvers on main. Member resolvers are written `&Class::name` (the namespace
# is the file's folder), free functions fully qualified; match on the last two name components.
blob = subprocess.run(['git', '-C', REPO, 'grep', '-h', '-A6', 'MACRO_FUNCTION_RESOLVER', 'origin/main', '--',
                       'src/OpenSHC'], capture_output=True, text=True, encoding='utf-8', errors='replace').stdout
RES = re.compile(r'Address::SHC_3BB0A8C1_(0x[0-9A-Fa-f]+)\s*,\s*&\s*([\w:]+)\s*[,)]')
tail2 = collections.defaultdict(set)
for m in RES.finditer(' '.join(blob.splitlines())):
    parts = m.group(2).replace('_Func', '').split('::')
    tail2['::'.join(parts[-2:])].add(int(m.group(1), 16))


class _N(dict):
    def get(self, name, default=None):
        c = tail2.get('::'.join(name.split('::')[-2:]), set())
        return next(iter(c)) if len(c) == 1 else default


name2addr = _N()

# ---- function-visibility.txt
entries = []  # (caller_addr, callee_addr, caller_name, callee_name)
header_entries = []
unknown = set()
caller = None
for line in git('show', 'origin/main:cmake/function-visibility.txt').split('\n'):
    if not line.strip() or line.lstrip().startswith('#'):
        continue
    name = line.strip()
    if line[0] not in ' \t':
        caller = name
        continue
    a, b = name2addr.get(caller), name2addr.get(name)
    if b in HEADER:
        header_entries.append((caller, name))
        continue
    if a is None or b is None or a not in idx or b not in idx:
        unknown.add(caller if a is None or a not in idx else name)
        continue
    entries.append((a, b, caller, name))
print('visibility entries (caller, callee pairs):', len(entries), ' to header functions:', len(header_entries),
      ' names not resolved:', len(unknown))

# ---- call pairs from the image
pairs = {}
for r in csv.DictReader(open(D + r'\pairs.tsv', encoding='utf-8'), delimiter='\t'):
    pairs[(int(r['caller'], 16), int(r['callee'], 16))] = r
must_cut = []  # (lo_index, hi_index): at least one unit start in (lo, hi]
for (a, b), r in pairs.items():
    if a not in idx or b not in idx or r['same_cycle']:
        continue
    if r['callee_below'] == 'NO' and a != b:
        must_cut.append((idx[a], idx[b]))            # upward call: callee is in a later unit
    elif int(r['reload'] or 0) > 0 and int(r['kept'] or 0) == 0:
        must_cut.append((idx[b], idx[a]))            # callee below but reloaded: an earlier unit

# ---- classify each visibility entry against the image
kinds = collections.Counter()
bad = []
join = []  # index intervals that must be one unit
for a, b, cn, en in entries:
    r = pairs.get((a, b))
    if b > a:
        kinds['callee ABOVE caller (cannot be unit-mates)'] += 1
        bad.append((cn, en, 'callee above caller'))
        continue
    if r is None:
        kinds['no direct call found in the image'] += 1
        continue
    if int(r['kept'] or 0) > 0:
        kinds['KEPT register in the original (proven)'] += 1
    elif int(r['reload'] or 0) > 0:
        kinds['RELOAD in the original (original did not know the callee)'] += 1
        bad.append((cn, en, 'reload'))
        continue
    else:
        kinds['callee below caller, no register trace'] += 1
    join.append((idx[b], idx[a]))
for k, v in kinds.most_common():
    print('  %4d  %s' % (v, k))

# proven spans from the research map
span_iv = {}
for i, f in enumerate(funcs):
    if f['span']:
        lo, hi = span_iv.get(f['span'], (i, i))
        span_iv[f['span']] = (min(lo, i), max(hi, i))
proven = sorted(span_iv.values())


def merge(ivs):
    out = []
    for lo, hi in sorted(ivs):
        if out and lo <= out[-1][1]:
            out[-1][1] = max(out[-1][1], hi)
        else:
            out.append([lo, hi])
    return out


def violates(lo, hi):
    """a joined interval [lo, hi] may not contain a whole must-cut window (c, d] with lo <= c and d <= hi"""
    return [(c, d) for c, d in must_cut if lo <= c and d <= hi]


# ---- step 1: proven spans; step 2: add the visibility entries that the image does not contradict
core = merge(proven)
vis_only = merge(join)
both = merge(proven + join)
conflicts = []
for lo, hi in both:
    v = violates(lo, hi)
    if v:
        conflicts.append((lo, hi, len(v)))
print('proven spans:', len(core), 'functions', sum(h - l + 1 for l, h in core))
print('visibility-only hulls:', len(vis_only), 'functions', sum(h - l + 1 for l, h in vis_only))
print('proven + visibility hulls:', len(both), 'functions', sum(h - l + 1 for l, h in both),
      ' hulls that swallow a must-cut window:', len(conflicts))

# drop the visibility joins that create a conflict, one by one (largest first), keep the rest
keep_join = []
dropped = []
for iv in sorted(join, key=lambda x: x[1] - x[0]):
    trial = merge(proven + keep_join + [iv])
    if any(violates(lo, hi) for lo, hi in trial if lo <= iv[0] and iv[1] <= hi):
        dropped.append(iv)
    else:
        keep_join.append(iv)
blocks = merge(proven + keep_join)
print('after dropping %d conflicting joins: %d blocks, %d functions' % (
    len(dropped), len(blocks), sum(h - l + 1 for l, h in blocks)))

# ---- step 3: cut the rest. Boundaries may only sit outside blocks. Greedy minimal stabbing of the must-cut
# windows gives the fewest units; then add "probable" cuts where the class population changes for good.
inblock = [False] * N
for lo, hi in blocks:
    for i in range(lo + 1, hi + 1):
        inblock[i] = True          # a unit may start at lo, not inside (lo, hi]
allowed = [not inblock[i] for i in range(N)]

cuts = set()
for c, d in sorted(must_cut, key=lambda x: x[1]):
    if any(c < s <= d for s in cuts):
        continue
    s = d
    while s > c and not allowed[s]:
        s -= 1
    if s > c:
        cuts.add(s)
    else:
        print('  unsatisfiable must-cut', hex(funcs[c]['a']), hex(funcs[d]['a']))
print('minimal boundaries:', len(cuts), '-> at least', len(cuts) + 1, 'units')


def family(cls):
    c = cls.split('::')
    if cls in ('?', 'Map::Version'):
        return None
    if c[0] == 'UI':
        return 'UI'                 # every menu item/modal/view has its own namespace in our naming
    return c[-1] if len(c) == 1 else '::'.join(c[:3])


# probable cuts: position i (allowed) where the families seen in the W functions after i never occur in the
# unit so far, i.e. a new population starts. Units emitted bottom-up repeat their own class sequence per call
# depth, so a population change that persists is the signature of a new file.
W = 12
starts = sorted(cuts | {0})
prob = set()
for u, s in enumerate(starts):
    e = starts[u + 1] if u + 1 < len(starts) else N
    seen = collections.Counter()
    base = s
    for i in range(s, e):
        fam = family(funcs[i]['cls'])
        if i - base >= W and allowed[i]:
            nxt = [family(funcs[j]['cls']) for j in range(i, min(i + W, e))]
            nxt = [x for x in nxt if x]
            if len(nxt) >= W - 2 and all(seen[x] == 0 for x in nxt):
                later = collections.Counter(family(funcs[j]['cls']) for j in range(i, e))
                back = sum(later[x] for x in seen if x and seen[x] >= 3)
                if back <= 2:           # the old population does not come back
                    prob.add(i)
                    seen = collections.Counter()
                    base = i
        if fam:
            seen[fam] += 1
print('probable extra boundaries (population change):', len(prob), '-> design has', len(cuts | prob) + 1, 'units')

# ---- write the design
allcuts = sorted(cuts | prob | {0})
rows = []
for u, s in enumerate(allcuts):
    e = allcuts[u + 1] if u + 1 < len(allcuts) else N
    fs = funcs[s:e]
    cl = collections.Counter(f['cls'] for f in fs)
    spans = sorted({f['span'] for f in fs if f['span']})
    nvis = sum(1 for lo, hi in keep_join if s <= lo and hi < e)
    rows.append(dict(unit=u + 1, first='%08X' % fs[0]['a'], last='%08X' % fs[-1]['a'], functions=len(fs),
                     bytes=sum(f['size'] for f in fs), start_is='forced' if s in cuts or s == 0 else 'probable',
                     proven_spans=','.join(map(str, spans)), visibility_entries_inside=nvis,
                     first_name=fs[0]['name'], last_name=fs[-1]['name'],
                     classes=', '.join('%s x%d' % kv for kv in cl.most_common(6))))
with open(D + r'\unit-design.tsv', 'w', encoding='utf-8', newline='\n') as f:
    w = csv.DictWriter(f, list(rows[0].keys()), delimiter='\t', lineterminator='\n')
    w.writeheader()
    w.writerows(rows)
for r in rows:
    print('%2d %s-%s %4d fn %7d B %-8s spans=%-8s vis=%-3d %s' % (
        r['unit'], r['first'], r['last'], r['functions'], r['bytes'], r['start_is'], r['proven_spans'],
        r['visibility_entries_inside'], r['classes'][:110]))

print('\ncontradicted visibility entries:', len(bad))
c = collections.Counter((b[1].split('::')[-1], b[2]) for b in bad)
for (callee, why), n in c.most_common():
    print('  %3d x -> %s (%s)' % (n, callee, why))
print('dropped joins (would swallow a forced boundary):', len(dropped))
for lo, hi in dropped[:20]:
    print('   %s %s  ..  %s %s' % ('%08X' % funcs[lo]['a'], funcs[lo]['name'], '%08X' % funcs[hi]['a'], funcs[hi]['name']))

# ---- how the manifest sits in the design
import bisect
def unit_of(i):
    return bisect.bisect_right(allcuts, i)
same = cross = 0
crossc = collections.Counter()
for a, b, cn, en in entries:
    if unit_of(idx[a]) == unit_of(idx[b]):
        same += 1
    else:
        cross += 1
        crossc[(en.split('::')[-1], '%08X' % b, unit_of(idx[b]), unit_of(idx[a]))] += 1
print('\nmanifest entries inside one design unit: %d, crossing units: %d' % (same, cross))
for (callee, addr, ub, ua), n in crossc.most_common():
    print('  %3d x  %s (%s, unit %d) seen from unit %d' % (n, callee, addr, ub, ua))
nocall = [(cn.split('::')[-1], en.split('::')[-1]) for a, b, cn, en in entries if (a, b) not in pairs and b <= a]
print('entries without a direct call in the image:', len(nocall), nocall[:12])
print('unresolved manifest names:', sorted(unknown)[:13])

with open(D + r'\unit-design-functions.tsv', 'w', encoding='utf-8', newline='\n') as f:
    f.write('address\tname\tclass\tsize\tunit\tproven_span\n')
    for a in header_funcs:
        f.write('\t'.join(('%08X' % a, hdr_names.get(a, ''), 'header', '', 'H', '')) + '\n')
    for i, fn in enumerate(funcs):
        f.write('%08X\t%s\t%s\t%d\t%d\t%s\n' % (fn['a'], fn['name'], fn['cls'], fn['size'], unit_of(i),
                                                 fn['span'] or ''))
