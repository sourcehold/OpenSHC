"""Where the original defined its globals: the data counterpart of unit_design.py, read off the image.

usage:   python tools/compiler-internals/data_design.py [--sizes FILE]     (from the repository root)

Inputs:  _original/Stronghold Crusader.exe       the image (capstone reads every game function of unit-map.tsv)
         tools/compiler-internals/unit-data/unit-map.tsv   every game function, its proposed unit and proven span
         src/OpenSHC/Globals/*.hpp               the 830 typed globals (address, name, type, ConstructedInstance),
                                                 as struct resolvers or already converted to plain declarations
         src/OpenSHC/Global/Init/*.cpp           SYNTHETIC markers: the dynamic initializer of each constructed global
         MSVC1400-SP1                            the bundled cl.exe, for sizeof() of every global (one probe compile);
                                                 --sizes FILE reuses a table of `address<TAB>size` lines instead
Output:  tools/compiler-internals/unit-data/data-map.tsv, one row per typed global, and a printed summary.

What the image says (see the data-units write-up for the measurements):

- MSVC lays out an object's initialized globals in `.data` in definition order and its zero/uninitialized globals in
  `.bss` (the tail of `.data` in the image, from 0xB95780) in an order of its own (not the definition order; probe
  data-units-work/probe1), and the linker concatenates the objects' contributions in link order. C++ has no
  communal data, so every global sits in the contribution of the object that defines it.
- Link order is code order: the proposed units of unit-map.tsv lie in `.text` in link order. So the addresses
  referenced by the functions of one code *piece* (a maximal run of functions with the same unit and proven span)
  are anchors, and the data of the image should split into consecutive blocks, one per piece, in piece order.
- Dynamic initializers go to `.text$yc` (probe1), which the linker sorts after `.text`: the block 0x59A170..0x59CCD0
  lists the constructed globals in link order and, inside an object, in definition order (column init).

The tool fits that model. An item is a typed global in .bss and .rdata (a class object or an array cannot span two
objects) and a single referenced address in the initialized .data (the project typed several objects' initialized
data as one *DefinedData struct there); referenced addresses outside every typed global are items too. An item is
an anchor when the functions referencing it all lie in one piece, or at least in one unit. Per section the tool
walks the anchors in address order and picks for each a piece, non-decreasing along the section, agreeing with as
many anchors as possible (dynamic programming; ties go to the earlier piece). A state after the last piece, `tail`,
stands for objects with no game code (data-only objects, and the CRT). Each typed global then gets an owner:
  anchors inside the global all in one piece       -> that piece  (evidence `own`)
  anchors inside it in several pieces              -> none: an aggregate the project typed over several objects'
                                                      data (the *DefinedData structs); must be split first
  no anchor inside, both neighbouring anchors agree -> that piece  (evidence `between`)
  otherwise                                         -> none (`boundary`): it lies between two pieces' blocks
  only anchors against the fitted order inside it  -> none (`outlier`)
Columns: address size section name type constructed init users units spans owner owner_function evidence
`owner` is `span N`, `piece P` (functions outside a proven span), `tail`, or empty. `owner_function` names the
owner by one of its functions: for a span its first function (the key function-visibility.txt uses), for a piece
the function of the piece that references the most of the globals assigned to it (ties: the lower address).
"""
import bisect
import collections
import csv
import io
import os
import re
import struct
import subprocess
import sys

import capstone
from capstone import x86

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
UNIT_MAP = os.path.join(ROOT, 'tools', 'compiler-internals', 'unit-data', 'unit-map.tsv')
OUT = os.path.join(ROOT, 'tools', 'compiler-internals', 'unit-data', 'data-map.tsv')
EXE = os.path.join(ROOT, '_original', 'Stronghold Crusader.exe')
RES = re.compile(r'MACRO_STRUCT_RESOLVER\((.+),\s*(?:true|false),\s*Address::SHC_3BB0A8C1_0x([0-9A-Fa-f]+)\)\s*(\w+);')
PLAIN_MARK = re.compile(r'^// GLOBAL: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)\n// \w+::\w+$', re.M)
PLAIN_DECL = re.compile(r'^extern (?!__declspec)(.+);$', re.M)
SYNTH = re.compile(r'// SYNTHETIC: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)\n// `dynamic initializer for .*?,(\d+)>::instance')
SYNTH_PLAIN = re.compile(r"// SYNTHETIC: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)\n// \w+::`dynamic initializer for '(\w+)''")


def sections(exe):
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    nsec = struct.unpack_from('<H', exe, pe + 6)[0]
    opt = struct.unpack_from('<H', exe, pe + 20)[0]
    base = struct.unpack_from('<I', exe, pe + 24 + 28)[0]
    out = {}
    for i in range(nsec):
        name, vs, va, rs, ra = struct.unpack_from('<8sIIII', exe, pe + 24 + opt + 40 * i)
        out[name.rstrip(b'\0').decode()] = (base + va, vs, rs, ra)
    return out


def globals_table():
    d = os.path.join(ROOT, 'src', 'OpenSHC', 'Globals')
    out = []
    for f in sorted(os.listdir(d)):
        if f.endswith('.hpp'):
            t = io.open(os.path.join(d, f), encoding='utf-8').read()
            m = RES.search(t)
            ns = re.search(r'^namespace (\w+) \{', t, re.M)
            ns = ns.group(1) if ns else ''
            if m:
                out.append(dict(file=f, type=m.group(1).strip(), address=int(m.group(2), 16), name=m.group(3),
                                ns=ns, constructed='ConstructedInstance' in t, expr='%s::%s::instance' % (ns, m.group(3))))
                continue
            # a global already converted to a plain variable (tools/reimplementation-control/convert_globals.py)
            mark = PLAIN_MARK.search(t)
            decl = PLAIN_DECL.search(t)
            if mark and decl:
                name = f[:-4]
                out.append(dict(file=f, type=decl.group(1).replace(' ' + name, '', 1).strip(),
                                address=int(mark.group(1), 16), name=name, ns=ns, constructed=False,
                                expr='%s::%s' % (ns, name)))
    return sorted(out, key=lambda g: g['address'])


def probe_sizes(rows):
    """sizeof() of every global, from one compile of the bundled cl.exe (the sizes land in a /FA listing)."""
    import shutil
    import tempfile
    tc =os.path.join(ROOT, 'MSVC1400-SP1')
    work = tempfile.mkdtemp(dir=os.path.join(ROOT, 'build-RelWithDebInfo') if os.path.isdir(
        os.path.join(ROOT, 'build-RelWithDebInfo')) else None)
    src = ['#include "precomp/pch.h"'] + ['#include "OpenSHC/Globals/%s"' % r['file'] for r in rows]
    src += ['extern "C" const unsigned probe_sizes[] = {'] + ['    sizeof(%s),' % r['expr']
                                                            for r in rows] + ['};']
    io.open(os.path.join(work, 'sizes.cpp'), 'w').write('\n'.join(src) + '\n')
    env = dict(os.environ)
    env['PATH'] = os.pathsep.join([os.path.join(tc, 'VC', 'bin'), os.path.join(tc, 'Common7', 'IDE'), env['PATH']])
    env['INCLUDE'] = os.pathsep.join(
        [os.path.join(tc, 'VC', 'include'), os.path.join(tc, 'VC', 'PlatformSDK', 'Include'), os.path.join(ROOT, 'src'),
         os.path.join(ROOT, 'src', 'precomp')] +
        [os.path.join(ROOT, 'dependencies', p) for p in ('recreated/include', 'DXSDK_Aug2007/include', 'pklib',
                                                         'ucp3/include', 'lua/include')])
    try:
        r = subprocess.run([os.path.join(tc, 'VC', 'bin', 'cl.exe'), '/nologo', '/c', '/EHsc', '/DOPEN_SHC_DLL',
                            '/DREIMPLEMENTED_CRT=0', '/FAs', '/Fasizes.asm', '/Fosizes.obj', 'sizes.cpp'],
                           cwd=work, env=env, capture_output=True, text=True)
        if r.returncode:
            sys.exit('data_design: the sizeof probe did not compile:\n' + r.stdout[-3000:])
        asm = io.open(os.path.join(work, 'sizes.asm'), errors='replace').read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    # From the table's own definition: `PUBLIC _probe_sizes` comes first, and the constants of the precompiled
    # header (std::_Iosb's DD lines) can lie between the two.
    table = re.search(r'^_probe_sizes\s', asm, re.M)
    vals = [int(v, 16) for v in re.findall(r'\bDD\s+([0-9a-fA-F]+)H', asm[table.start():])][:len(rows)]
    return vals


def main(argv):
    exe = open(EXE, 'rb').read()
    secs = sections(exe)
    tva, _, _, tra = secs['.text']
    rva, rvs, _, _ = secs['.rdata']
    dva, dvs, drs, dra = secs['.data']
    raw = exe[dra:dra + drs]
    last = len(raw.rstrip(b'\0'))
    bss_start = dva + ((last + 15) & ~15)  # .bss is merged into .data: the initialized part ends here
    bounds = [('rdata', rva, rva + rvs), ('data', dva, bss_start), ('bss', bss_start, dva + dvs)]

    def section(a):
        for n, lo, hi in bounds:
            if lo <= a < hi:
                return n
        return None

    funcs = list(csv.DictReader(io.open(UNIT_MAP, encoding='utf-8'), delimiter='\t'))
    pieces, piece_of = [], {}
    for r in funcs:
        key = (r['unit'], r['proven_span'])
        if not pieces or pieces[-1]['key'] != key:
            pieces.append(dict(key=key, first=r['address'], unit=int(r['unit']), span=int(r['proven_span'])))
        piece_of[r['address']] = len(pieces) - 1
    span_first = {}
    for r in funcs:
        if r['proven_span'] != '0':
            span_first.setdefault(int(r['proven_span']), r['address'])
    unit_pieces = collections.defaultdict(set)
    for i, p in enumerate(pieces):
        unit_pieces[p['unit']].add(i)

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    users = collections.defaultdict(set)  # referenced address -> function addresses
    lo_all, hi_all = rva, dva + dvs
    for r in funcs:
        a, n = int(r['address'], 16), int(r['size'])
        for ins in md.disasm(exe[a - tva + tra:a - tva + tra + n], a):
            for op in ins.operands:
                v = None
                if op.type == x86.X86_OP_MEM:
                    v = op.mem.disp & 0xffffffff
                elif op.type == x86.X86_OP_IMM:
                    v = op.imm & 0xffffffff
                if v is not None and lo_all <= v < hi_all:
                    users[v].add(r['address'])

    rows = globals_table()
    if '--sizes' in argv:
        sz = dict((int(l.split('\t')[0], 16), int(l.split('\t')[1])) for l in io.open(argv[argv.index('--sizes') + 1])
                  if l[:1] != 'a')
        sizes = [sz[r['address']] for r in rows]
    else:
        files = sorted(r['file'] for r in rows)
        by_file = dict(zip(files, probe_sizes(sorted(rows, key=lambda r: r['file']))))
        sizes = [by_file[r['file']] for r in rows]
    starts = [r['address'] for r in rows]

    def typed(v):
        i = bisect.bisect_right(starts, v) - 1
        return i if i >= 0 and v < starts[i] + max(sizes[i], 1) else None

    # Items: in .bss and .rdata a typed global is one item (a class object or array cannot span two objects); in the
    # initialized .data every referenced address is its own item, because the project typed several objects'
    # initialized data as one *DefinedData struct there. Referenced addresses outside any typed global are items too.
    item_users = collections.defaultdict(set)
    for v, fs in users.items():
        i = typed(v)
        if i is not None and section(v) != 'data':
            item_users[starts[i]].update(fs)
        else:
            item_users[v].update(fs)
    per = collections.defaultdict(set)  # global index -> users
    for v, fs in users.items():
        i = typed(v)
        if i is not None:
            per[i].update(fs)

    def allowed_of(fs):
        ps = set(piece_of[f] for f in fs)
        us = set(pieces[p]['unit'] for p in ps)
        if len(ps) == 1:
            return frozenset(ps)
        if len(us) == 1:
            return frozenset(unit_pieces[next(iter(us))])
        return None

    anchors = collections.defaultdict(list)
    for v, fs in item_users.items():
        allowed = allowed_of(fs)
        if allowed is not None:
            anchors[section(v)].append((v, allowed))
    tail = len(pieces)
    state = {}  # agreeing anchor address -> piece (or tail)
    outliers = {}
    unit_level = set()
    agree = collections.Counter()
    for sec, _, _ in bounds:
        seq = sorted(anchors[sec])
        n_states = tail + 1
        best = [0] * n_states
        back = []
        for v, allowed in seq:
            pref, arg = [], []
            m, mi = -1, 0
            for s in range(n_states):
                if best[s] > m:
                    m, mi = best[s], s
                pref.append(m)
                arg.append(mi)
            back.append(arg)
            best = [pref[s] + (1 if s in allowed else 0) for s in range(n_states)]
        s = max(range(n_states), key=lambda k: (best[k], -k))
        for i in range(len(seq) - 1, -1, -1):
            v, allowed = seq[i]
            same_unit = s != tail and all(pieces[p]['unit'] == pieces[s]['unit'] for p in allowed)
            if s in allowed:
                state[v] = s
                agree[(sec, 'piece')] += 1
            elif same_unit:
                state[v] = s  # the data cannot split a unit into its pieces (they interleave): the unit agrees
                unit_level.add(v)
                agree[(sec, 'unit')] += 1
            else:
                outliers[v] = s
                agree[(sec, 'outlier')] += 1
            s = back[i][s]
    # Only the anchors that agree with the fitted order place anything; an outlier (an address referenced by one
    # unit only but lying in another unit's block) neither places its own global nor serves as a neighbour.
    anchor_addrs = sorted(state)
    outlier_addrs = sorted(outliers)

    inits = {}
    address_of = dict((r['name'], r['address']) for r in rows)
    idir = os.path.join(ROOT, 'src', 'OpenSHC', 'Global', 'Init')
    for f in os.listdir(idir):
        text = io.open(os.path.join(idir, f), encoding='utf-8', errors='replace').read()
        for m in SYNTH.finditer(text):
            inits[int(m.group(2))] = int(m.group(1), 16)
        for m in SYNTH_PLAIN.finditer(text):  # a global already converted to a plain variable
            if m.group(2) in address_of:
                inits[address_of[m.group(2)]] = int(m.group(1), 16)

    def label(s):
        if s == tail:
            return 'tail', ''
        p = pieces[s]
        if p['span']:
            return 'span %d' % p['span'], span_first[p['span']]
        return 'piece %d' % s, p['first']

    unit_of = dict((r['address'], r['unit']) for r in funcs)
    span_of = dict((r['address'], r['proven_span']) for r in funcs)
    summary = collections.Counter()
    decided = []
    cand = []
    for i, (r, size) in enumerate(zip(rows, sizes)):
        a = r['address']
        sec = section(a)
        i0 = bisect.bisect_left(anchor_addrs, a)
        i1 = bisect.bisect_left(anchor_addrs, a + max(size, 1))
        inside = set(state[v] for v in anchor_addrs[i0:i1])
        o0 = bisect.bisect_left(outlier_addrs, a)
        o1 = bisect.bisect_left(outlier_addrs, a + max(size, 1))
        if not inside and o1 > o0:
            s, ev = None, 'outlier'
        elif len(inside) == 1:
            s = next(iter(inside))
            ev = 'own' if any(v not in unit_level for v in anchor_addrs[i0:i1]) else 'own-unit'
        elif len(inside) > 1:
            s, ev = None, 'aggregate %s' % ','.join(label(x)[0] for x in sorted(inside))
        else:
            before = state[anchor_addrs[i0 - 1]] if i0 > 0 and section(anchor_addrs[i0 - 1]) == sec else None
            after = state[anchor_addrs[i1]] if i1 < len(anchor_addrs) and section(anchor_addrs[i1]) == sec else None
            if before is not None and before == after:
                s, ev = before, 'between'
            elif before is None and after is None:
                s, ev = None, 'no-anchors'
            else:
                s, ev = None, 'boundary %s|%s' % (label(before)[0] if before is not None else '-',
                                                  label(after)[0] if after is not None else '-')
        decided.append((s, ev))
        before = state[anchor_addrs[i0 - 1]] if i0 > 0 and section(anchor_addrs[i0 - 1]) == sec else None
        after = state[anchor_addrs[i1]] if i1 < len(anchor_addrs) and section(anchor_addrs[i1]) == sec else None
        cand.append(dict(inside=collections.Counter(state[v] for v in anchor_addrs[i0:i1]),
                         outlier=collections.Counter(outliers[v] for v in outlier_addrs[o0:o1]),
                         before=before, after=after))

    # Second source: the dynamic initializers (.text$yc) run in link order, and inside an object in definition
    # order. A constructed global the layout left unplaced, whose initializer sits between two initializers of
    # globals placed in one piece, belongs to that piece.
    by_init = sorted((inits[r['address']], i) for i, r in enumerate(rows) if r['address'] in inits)
    for k, (_, i) in enumerate(by_init):
        if decided[i][0] is not None:
            continue
        prev = [decided[j][0] for _, j in reversed(by_init[:k]) if decided[j][0] is not None][:1]
        nxt = [decided[j][0] for _, j in by_init[k + 1:] if decided[j][0] is not None][:1]
        if prev and nxt and prev == nxt:
            decided[i] = (prev[0], 'init-order')

    # Fallback for what the evidence leaves open, so that every global has a home (marked `fallback-*`, weak):
    #   aggregate  the piece holding most of the agreeing anchors inside it
    #   outlier    the piece whose block it lies in (the fitted piece of its anchors)
    #   boundary   of the two neighbouring pieces, the one whose unit references it most; on a tie the one before
    #   no-anchors the piece before it, else the last piece
    for i, (s, ev) in enumerate(decided):
        if s is not None:
            continue
        c = cand[i]
        kind = ev.split()[0]
        if kind == 'aggregate':
            s = sorted(c['inside'].items(), key=lambda kv: (-kv[1], kv[0]))[0][0]
        elif kind == 'outlier':
            s = sorted(c['outlier'].items(), key=lambda kv: (-kv[1], kv[0]))[0][0]
        else:
            sides = [x for x in (c['before'], c['after']) if x is not None]
            refs = collections.Counter(unit_of[f] for f in per.get(i, ()))
            if sides:
                s = sorted(sides, key=lambda x: (-refs.get(str(pieces[x]['unit']) if x != tail else '', 0),
                                                 sides.index(x)))[0]
            else:
                s = tail - 1
        decided[i] = (s, 'fallback-' + kind)
    for (r, (s, ev)) in zip(rows, decided):
        summary[(section(r['address']), ev.split()[0])] += 1

    # The function that names an owner: for a proven span its first function (the key function-visibility.txt uses
    # for the span); for a piece outside the spans the function of that piece that references the most of the
    # globals assigned to it (ties: the lower address) - e.g. WinMain for the piece that ends the code.
    votes = collections.defaultdict(collections.Counter)
    for i, (s, ev) in enumerate(decided):
        if s is not None and s != tail and not pieces[s]['span']:
            for f in per.get(i, ()):
                if piece_of[f] == s:
                    votes[s][f] += 1
    rep = {}
    for s, c in votes.items():
        rep[s] = sorted(c.items(), key=lambda kv: (-kv[1], kv[0]))[0][0]

    with io.open(OUT, 'w', encoding='utf-8', newline='\n') as o:
        o.write('address\tsize\tsection\tname\ttype\tconstructed\tinit\tusers\tunits\tspans\towner\t'
                'owner_function\tevidence\n')
        for i, ((r, size), (s, ev)) in enumerate(zip(zip(rows, sizes), decided)):
            a = r['address']
            owner, first = label(s) if s is not None else ('', '')
            if s is not None and s != tail and not pieces[s]['span']:
                first = rep.get(s, first)
            fs = per.get(i, set())
            units = collections.Counter(unit_of[f] for f in fs)
            spans = collections.Counter(span_of[f] for f in fs if span_of[f] != '0')
            o.write('%08x\t%d\t%s\t%s\t%s\t%d\t%s\t%d\t%s\t%s\t%s\t%s\t%s\n' % (
                a, size, section(a), r['name'], r['type'], r['constructed'], '%08x' % inits[a] if a in inits else '',
                len(fs), ','.join('%s:%d' % kv for kv in sorted(units.items(), key=lambda kv: int(kv[0]))),
                ','.join('%s:%d' % kv for kv in sorted(spans.items(), key=lambda kv: int(kv[0]))),
                owner, first, ev))

    print('data_design: .bss starts at 0x%X; %d pieces; anchors by section: agreeing with the fitted piece / with '
          'its unit / outliers' % (bss_start, len(pieces)))
    for sec, _, _ in bounds:
        print('  %-6s %5d / %4d / %4d' % (sec, agree[(sec, 'piece')], agree[(sec, 'unit')], agree[(sec, 'outlier')]))
    print('globals by section and evidence:')
    for k in sorted(summary):
        print('  %-6s %-10s %4d' % (k[0], k[1], summary[k]))
    print('wrote', os.path.relpath(OUT, ROOT))


if __name__ == '__main__':
    main(sys.argv[1:])
