"""Measure what source variants do to one function's register candidates.

usage: pressure_search.py FILE.cpp --name FUNC [--variants V.json] [--target T] [--all]
       pressure_search.py FILE.cpp --name FUNC --auto [--target T] [--rounds N] [--max K] [--kinds swap,hoist,...]

When structure already matches and the registers still differ, the original's compiler saw a
different set of register candidates, or ranked them differently: a value it kept in ebx we leave
in memory, a global it read from memory each time we hold in a register. GlobalRegAlloc serves the
candidates in key order and gives each the first free register, so the lever is the candidate
list itself. This runs the allocator under cdb (as kp3 does: every serve, its key and benefit, and
the register each candidate ends in) for the file as it is and for each variant, and prints one
table per variant next to the structure score, so a variant is judged by whether it moved the
candidate you meant to move and nothing structural broke.

V.json is a list of variants, each `{"label": "...", "edits": [["old", "new"], ...]}`. Every old
string must occur exactly once in FILE. Each variant is compiled from a copy beside FILE, so
includes resolve, and the copy is deleted afterwards. Without --variants only the file itself is
measured.

T names the register each candidate should end in, as in the original:
`_candidateTile=ebx,startCon=mem,_flatTileCount=ebp`. `mem` means never given a register. A
candidate is a named local, `G<num>` for an unnamed global field (kp3's sk=7 rows: read the
num off the baseline table), or `#<hex>` for a constant. A split candidate counts as a hit if
any of its pieces has that register. The variants are ranked by target hits, then structure.

--auto generates the variants itself from source_variants.py's catalogue of behaviour-preserving
rewrites (swap, hoist, cache, inline, commute, bound, widen, arms, orjoin, orsplit - see that file), scores every one,
keeps the best strict improvement and repeats from it for up to N rounds (default 5; K variants
per round, default 200). The score is (target hits, kind, -delta, raw quick_diff ratio), so
structure is never traded for a register. Without --target the probe is skipped and only
structure and raw count, which is quicker. The result goes to FILE.auto.cpp beside the source,
never into it: diff it, read every kept step (`cache?` and `widen?` steps need a check that the
type change keeps the behaviour), and copy what you keep.

Structure is structural_diff's kind/delta on a plain compile. For a file in
cmake/compiler-flags-gl.txt the allocator trace runs inside the LTCG link (slot_probe), but kind
here is still the plain compile's - confirm a winner with quick_gl.py.

Only named candidates are compared across variants: unnamed globals and constants are numbered per
compile, so their G<num> labels shift. --all prints them too (and every unchanged one).

A row reads `ebx(k86 b-88)`: the piece ended in ebx, was served with key 86, benefit -88. A
candidate whose every piece has benefit <= 0 is never offered a register; one with positive
benefit but a low key loses its register to whatever is served first. Levers that moved these
numbers in practice (C2_FINDINGS.md): a local read after an idiv/mul/call instead of before it
(spawnMotherOrChild: it stopped a re-split), one variable reused for two purposes, a field read
into a multi-use local, declaration order for equal keys, short vs int, a byte use.
"""

import json
import os
import re
import sys

import c2base  # noqa: F401  (slot_probe.run rebases through it)
import color_probe as cp
import slot_probe
from slot_probe import EQ, NL, GLOBAL_REG_ALLOC, COLOR_ENTRY, name_test

REGS = {1: 'eax', 2: 'ecx', 3: 'edx', 4: 'ebx', 5: 'esp', 6: 'ebp', 7: 'esi', 8: 'edi'}


def _ev(label, setreg):
    return ('"' + setreg + '; .printf ' + EQ + label + ' num=%x key=%d ben=%d sk=%x ' + EQ +
            ', poi(@$t2+0x1c), poi(@$t2+0xc), poi(@$t2+0x40), by(poi(@$t2)+4); '
            '.if (by(poi(@$t2)+4) == 0xd) { .printf ' + EQ + 'val=%x' + EQ +
            ', poi(poi(poi(@$t2)+0x28)+0x18) }; .printf ' + EQ + NL + EQ + '; ' + cp.NAME + '; gc"')


def probe(src, name, tag):
    """[(num, label, key, benefit)] in serve order, and {num: register} for every coloured piece."""
    bps = [
        ('0x10b0d350', _ev('SERVE', 'r $t2=@ebp')),
        ('0x10b0d476', '"r $t2=@ebp; .printf ' + EQ + 'CPRDONE num=%x reg=%x' + NL + EQ +
         ', poi(@$t2+0x1c), (poi(@$t2+0x10)-0x10d09f70)/0x60; gc"'),
    ]
    n = len(bps)
    gate = ('r $t7=poi(poi(@eax)+4); ' + name_test(name) + '; .if (@$t6 != 0) { .printf ' + EQ + 'FOUND' + NL +
            EQ + '; be 1-%d } .else { bd 1-%d }' % (n, n))
    lines = ['sxe ld:c2', 'g']
    lines += ['bp%d %s %s' % (i, a, c) for i, (a, c) in enumerate(bps, 1)]
    lines += ['bp%d %s "bd 1-%d; gc"' % (n + 1, COLOR_ENTRY, n), 'bd 1-%d' % n,
              'bp0 ' + GLOBAL_REG_ALLOC + ' "' + gate + '; gc"', 'g', 'q', '']
    txt = slot_probe.run(lines, src, tag)
    if not re.search(r'^FOUND', txt, re.M):
        print('  the allocator never ran for %s (compile error?) - see %s' % (name, slot_probe.out / (tag + '.log')))
        return None
    serves, regs = [], {}
    rows = txt.splitlines()
    for i, l in enumerate(rows):
        m = re.match(r'SERVE num=(\w+) key=(-?\d+) ben=(-?\d+) sk=(\w+)(?: val=(\w+))?', l)
        if m:
            num, key, ben, sk, val = m.groups()
            nxt = rows[i + 1].strip() if i + 1 < len(rows) else ''
            nm = re.match(r'N=(\w+)', nxt) or re.search(r'"(\w+)"', nxt)
            if val is not None:
                label = '#' + val
            elif nm:
                label = nm.group(1)
            else:
                label = 'G' + num
            serves.append((num, label, int(key), int(ben)))
            continue
        m = re.match(r'CPRDONE num=(\w+) reg=(\w+)', l)
        if m:
            regs[m.group(1)] = REGS.get(int(m.group(2), 16), 'r' + m.group(2))
    return serves, regs


def table(serves, regs):
    """{label: [(key, benefit, register), ...]} one entry per piece, first serve of each piece."""
    seen, t = set(), {}
    for num, label, key, ben in serves:
        if num in seen:
            continue
        seen.add(num)
        t.setdefault(label, []).append((key, ben, regs.get(num, 'mem')))
    return t


def structure(path, name):
    """(kind, delta, raw): structural_diff's mnemonic ratio and count delta, and quick_diff's full-line ratio."""
    import collections
    import difflib
    import asm_streams
    import quick_diff
    quick_diff.want = name
    orig, ours = asm_streams.streams(path)
    if ours is None:
        return None
    mo, mu = asm_streams.mnemonics(orig), asm_streams.mnemonics(ours)
    co, cu = collections.Counter(mo), collections.Counter(mu)
    delta = sum(abs(co[k] - cu[k]) for k in set(co) | set(cu))
    kind = difflib.SequenceMatcher(None, mo, mu, autojunk=False).ratio()
    raw = difflib.SequenceMatcher(None, orig, ours, autojunk=False).ratio()
    return kind, delta, raw


def evaluate(src, name, text, tag, use_probe=True):
    """(table or None, structure) for TEXT compiled in place of SRC; None if it does not compile."""
    path = src[:-4] + '__%s.cpp' % tag
    open(path, 'w', encoding='utf-8', newline='\n').write(text)
    try:
        st = structure(path, name)
        if st is None:
            return None
        t = None
        if use_probe:
            got = probe(path, name, tag)
            if got is None:
                return None
            t = table(*got)
        return t, st
    finally:
        os.remove(path)


def score(res, target):
    t, st = res
    return (hits(t, target) if (t is not None and target) else 0, round(st[0], 4), -st[1], round(st[2], 4))


def auto(src, name, target, rounds, kinds, limit):
    """Hill-climb over source_variants: keep the best strict improvement each round."""
    import source_variants
    text = open(src, encoding='utf-8').read()
    use_probe = bool(target)
    best = evaluate(src, name, text, 'auto0', use_probe)
    if best is None:
        sys.exit('the file itself does not compile')
    best_s = score(best, target)
    print('start   target %d/%d  kind %.4f  delta %d  raw %.4f' % (best_s[0], len(target), best_s[1], -best_s[2], best_s[3]))
    applied = []
    for r in range(rounds):
        cands = source_variants.variants(text, name, kinds)[:limit]
        print('round %d: %d variants' % (r + 1, len(cands)))
        top = None
        for i, (label, new) in enumerate(cands):
            res = evaluate(src, name, new, 'auto%d' % (i + 1), use_probe)
            if res is None:
                print('  %-50s does not compile' % label[:50])
                continue
            s = score(res, target)
            mark = ' +' if s > best_s else ''
            print('  %-50s target %d  kind %.4f  delta %d  raw %.4f%s' % (label[:50], s[0], s[1], -s[2], s[3], mark))
            if s > best_s and (top is None or s > top[0]):
                top = (s, label, new, res)
        if top is None:
            print('no improving variant; stopping')
            break
        best_s, label, text, best = top
        applied.append(label)
        print('-> keep: %s' % label)
    out = src[:-4] + '.auto.cpp'
    open(out, 'w', encoding='utf-8', newline='\n').write(text)
    print('\napplied: %s' % ('; '.join(applied) or 'nothing'))
    print('final   target %d/%d  kind %.4f  delta %d  raw %.4f' % (best_s[0], len(target), best_s[1], -best_s[2], best_s[3]))
    print('result written to %s (not compiled into the build; diff it against the source and copy what you keep)' % out)
    if best[0] is not None:
        for label in target:
            print('  %-22s %s  <- want %s' % (label, fmt(best[0].get(label, [])), target[label]))


def hits(t, target):
    n = 0
    for label, want in target.items():
        if any(r == want for _k, _b, r in t.get(label, [('', '', 'mem')])):
            n += 1
    return n


def fmt(pieces):
    return ' '.join('%s(k%d b%d)' % (r, k, b) for k, b, r in pieces)


def main():
    args = [a for a in sys.argv[1:]]
    if '--name' not in args or not args or args[0].startswith('-'):
        sys.exit(__doc__)
    src = os.path.abspath(slot_probe.common.INVOCATION_DIR / args[0]) if not os.path.isabs(args[0]) else args[0]
    name = args[args.index('--name') + 1]
    variants = [{'label': 'base', 'edits': []}]
    if '--variants' in args:
        p = args[args.index('--variants') + 1]
        p = p if os.path.isabs(p) else os.path.join(str(slot_probe.common.INVOCATION_DIR), p)
        variants += json.load(open(p, encoding='utf-8'))
    target = {}
    if '--target' in args:
        for kv in args[args.index('--target') + 1].split(','):
            k, v = kv.split('=')
            target[k.strip()] = v.strip()
    show_all = '--all' in args
    os.environ.setdefault('OPENSHC_PROBE_GL', '1' if slot_probe.is_gl(src) else '0')
    if '--auto' in args:
        rounds = int(args[args.index('--rounds') + 1]) if '--rounds' in args else 5
        limit = int(args[args.index('--max') + 1]) if '--max' in args else 200
        kinds = args[args.index('--kinds') + 1].split(',') if '--kinds' in args else None
        auto(src, name, target, rounds, kinds, limit)
        return

    text = open(src, encoding='utf-8').read()
    base_t = None
    results = []
    for i, v in enumerate(variants):
        body = text
        for old, new in v['edits']:
            if body.count(old) != 1:
                print('%s: edit occurs %d times, skipped: %r' % (v['label'], body.count(old), old[:60]))
                body = None
                break
            body = body.replace(old, new)
        if body is None:
            continue
        path = src if not v['edits'] else src[:-4] + '__ps%d.cpp' % i
        if path != src:
            open(path, 'w', encoding='utf-8', newline='\n').write(body)
        try:
            got = probe(path, name, 'ps%d' % i)
            st = structure(path, name) if got else None
        finally:
            if path != src:
                os.remove(path)
        if got is None:
            print('=== %s   skipped' % v['label'])
            continue
        t = table(*got)
        base_t = base_t or t
        results.append((v['label'], st, t))

        print('=== %s   kind %s  delta %s  raw %s   target %d/%d' % (
            v['label'], *(('%.4f' % st[0], st[1], '%.4f' % st[2]) if st else ('?', '?', '?')),
            hits(t, target), len(target)))
        for label in t:
            changed = t[label] != base_t.get(label)
            named = not label.startswith(('G', '#'))
            # unnamed globals and pieces are numbered per compile, so G<num> is not comparable across variants
            if show_all or label in target or (named and (changed or v['label'] == 'base')):
                mark = '' if label not in target else ('  <- want %s' % target[label])
                print('  %-22s %s%s' % (label, fmt(t[label]), mark))
        gone = [lb for lb in base_t if lb not in t and not lb.startswith(('G', '#'))]
        if gone:
            print('  (no longer a candidate: %s)' % ', '.join(gone))

    if len(results) > 1:
        print('\nranked:')
        for label, st, t in sorted(results, key=lambda r: (-hits(r[2], target), -(r[1][0] if r[1] else 0),
                                                            r[1][1] if r[1] else 1e9)):
            print('  %-24s target %d/%d  kind %s  delta %s' % (
                label, hits(t, target), len(target), '%.4f' % st[0] if st else '?', st[1] if st else '?'))


if __name__ == '__main__':
    main()
