"""What the post-allocation scheduler saw, and why it issued the instructions in the order it did.

usage: sched_probe.py FILE.cpp --name FUNC [--block N] [--all]

`tuple_dump.py --at preencode` is the last stream a phase breakpoint can show, and it is still in
IL (source) order. The final order is made after it, inside the encoding phase, by c2's list
scheduler, one basic block at a time. This prints that scheduler's own data for one function:

* `SchComputeStaticPriority` (0x10c71f00) walks the block's dependency graph. The list header is at
  `[0x10d0fb88]` (first node, last node); a node is
      +0x00 next   +0x04 previous   +0x08 predecessor edges   +0x0c successor edges
      +0x1c the tuple   +0x24 / +0x28 unscheduled predecessors (all / hard)   +0x26 a weight
      +0x2c static priority   +0x30 current priority   +0x34 earliest cycle   +0x38 height
      +0x40 flags: 1 on the critical path, 2 branch or compare, 4 memory source, 0x10 issued
  and a successor edge is  +0x00 next   +0x0c the target node   +0x14 latency   +0x16 kind.
  height = 1 + max over successors (successor height + latency), and
  priority = flag2 << s0 | height << s1 | weight << s2 | flag1 << s3 | flag4 << s5, the shifts read
  from the table at `[0x10d07b8c]` (for these functions: branch/compare 23, memory source 15,
  height and weight 10).
* `SchSelectInstrs` (0x10c722c0) then issues, each cycle, the first node of the ready list (kept in
  priority order, ties in IL order) whose earliest cycle has come; 0x10c723c8 is where a node is
  marked issued.

Output, per block that the scheduler reordered (`--all`: every block):

    #  issued  pri     h  flags  instruction                              <- waits for
    0     0    0x0c00  3  .      mov esi, edi
    3     4    0x8800  2  M      mov cx, word ptr [...+258][esi]          <- 2 (lat 0)

`#` is the IL position, `issued` the position the scheduler gave it, `<- waits for` the nodes with
an edge into this one: IL position, latency, and what the two instructions share - `reg` a
register (a value handed on, or a register one of them overwrites), `mem` memory, `stack/call`,
`flags`. An instruction that the original issues later than ours is one that had an edge ours lacks;
one it issues earlier had a higher priority or lacked an edge.

Two kinds of edge matter for matching:
* `mem` between a store and a later load is an alias edge: a store through a pointer, a reference
  or to an address-taken local orders every later load that might read it, a plain member store
  does not (msvc-backend.md, "Post-allocation scheduler"). This one the source controls
  (UpdateTower2: `animationFrame = 0` through an `int*` keeps the following load behind it).
* `reg` where the later instruction overwrites a register the earlier one still reads. The
  scheduler runs after register allocation, so another register choice gives another order with
  no source difference (createAnimal: ours loads `x` into ecx, which the store before it still
  uses; the original loads it into eax and issues it first). Such an order difference is part of
  the register difference, not a second one.

Each run is one compile of FILE.cpp under cdb. FILE.cpp is compiled on its own, as tuple_dump.py
does, so for a member of a unit check that the block looks the same as in the build.
"""

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import c2base
import slot_probe
import tuple_dump as td
from slot_probe import EQ, NL, out, run

Q, N = td.Q, td.N
STATIC_PRIORITY_DONE = '0x10c720be'   # SchComputeStaticPriority's epilogue
ISSUED = '0x10c723c8'                 # SchSelectInstrs: `or byte ptr [edi + 0x40], 0x10`
LIST = '0x10d0fb88'
SHIFTS = '0x10d07b8c'


def nodes_script():
    return [
        '.printf ' + Q + 'SBLK s0=%d s1=%d s2=%d s3=%d s5=%d' + N + Q +
        ', poi(poi(%s))&0xffff, poi(poi(%s)+2)&0xffff, poi(poi(%s)+4)&0xffff, poi(poi(%s)+6)&0xffff, poi(poi(%s)+0xa)&0xffff'
        % ((SHIFTS,) * 5),
        'r $t1=poi(poi(%s)); r $t2=poi(poi(%s)+4); r $t0=0' % (LIST, LIST),
        '.while ((@$t1 != 0) & (@$t0 < 0n4000)) {',
        '  .printf ' + Q + 'SN %x tup=%x pri=%x h=%x fl=%x w=%x' + N + Q +
        ', @$t1, poi(@$t1+0x1c), poi(@$t1+0x2c), poi(@$t1+0x38)&0xffff, poi(@$t1+0x40)&0xff, poi(@$t1+0x26)&0xffff;',
        '  r $t3=poi(@$t1+0xc); r $t4=0;',
        '  .while ((@$t3 != 0) & (@$t4 < 0n400)) { .printf ' + Q + 'SE %x %x lat=%x ty=%x fl=%x' + N + Q +
        ', @$t1, poi(@$t3+0xc), poi(@$t3+0x14)&0xffff, poi(@$t3+0x16)&0xff, poi(@$t3+0x10); r $t3=poi(@$t3); r $t4=@$t4+1 };',
        '  .if (@$t1 == @$t2) { r $t1=0 } .else { r $t1=poi(@$t1) }; r $t0=@$t0+1 }',
        '.printf ' + Q + 'SEND' + N + Q,
    ]


def probe(src, name):
    dump = out / 'tupdump.cdb'
    slot_probe.common.write_text(dump, c2base.rebase('\r\n'.join(td.dump_script()) + '\r\n'))
    nodes = out / 'schednodes.cdb'
    slot_probe.common.write_text(nodes, c2base.rebase('\r\n'.join(nodes_script()) + '\r\n'))
    pre = td.PHASE_BY_NAME['preencode'][1]
    gate = ('r $t7=poi(poi(@eax)+4); ' + slot_probe.name_test(name) + '; .if (@$t6 != 0) { r $t9=@eax; .printf '
            + EQ + 'FOUND' + NL + EQ + '; be 1-3 } .else { r $t9=0; bd 1-3 }')
    esc = lambda p: str(p).replace('\\', '\\\\')
    lines = ['sxe ld:c2', 'g',
             'bp1 %s "$$>a<%s @$t9 preencode; gc"' % (pre, esc(dump)),
             'bp2 %s "$$><%s; gc"' % (STATIC_PRIORITY_DONE, esc(nodes)),
             'bp3 %s ".printf %sPICK %%x%s%s, @edi; gc"' % (ISSUED, EQ, NL, EQ),
             'bd 1-3',
             'bp0 ' + td.INITIAL + ' "' + gate + '; gc"',
             'g', 'q', '']
    txt = run(lines, src, 'sched-%s-%s' % (os.path.basename(src)[:-4], name))
    if 'Malformed' in txt or 'Syntax error' in txt:
        sys.exit('cdb rejected a command - see ' + str(out))
    if 'FOUND' not in txt:
        sys.exit('function %s not seen at dop2_InitialOptsAndSetup - check the name' % name)
    return txt


def tuple_text(txt):
    """{tuple address: text} from the preencode dump."""
    data = td.parse(txt)
    text = {}
    if 'preencode' not in data:
        return text
    for l in td.Renderer().render(data['preencode'], True, True):
        m = re.match(r'\s+(.*?)\s+; ([0-9a-f]+) k=[0-9a-f]+ f=[0-9a-f]+ w=[0-9a-f]+(?:\s+; line (\d+))?', l)
        if m:
            text[int(m.group(2), 16)] = (re.sub(r'\s+', ' ', m.group(1)), m.group(3))
    return text


def blocks(txt):
    """[(shifts, [node dict in IL order], {node: issue index})]"""
    res, cur, picks = [], None, None
    for line in txt.splitlines():
        line = line.strip()
        if line.startswith('SBLK'):
            sh = dict((k, int(v)) for k, v in re.findall(r'(s\d)=(\d+)', line))
            cur, picks = [], {}
            res.append((sh, cur, picks))
        elif line.startswith('SN ') and cur is not None:
            m = re.match(r'SN ([0-9a-f]+) tup=([0-9a-f]+) pri=([0-9a-f]+) h=([0-9a-f]+) fl=([0-9a-f]+) w=([0-9a-f]+)', line)
            if m:
                a, t, p, h, f, w = [int(x, 16) for x in m.groups()]
                cur.append({'node': a, 'tup': t, 'pri': p, 'h': h, 'fl': f, 'w': w, 'succ': []})
        elif line.startswith('SE ') and cur:
            m = re.match(r'SE ([0-9a-f]+) ([0-9a-f]+) lat=([0-9a-f]+) ty=([0-9a-f]+)(?: fl=([0-9a-f]+))?', line)
            if m and cur[-1]['node'] == int(m.group(1), 16):
                cur[-1]['succ'].append((int(m.group(2), 16), int(m.group(3), 16), int(m.group(5) or '0', 16)))
        elif line.startswith('PICK ') and picks is not None:
            m = re.match(r'PICK ([0-9a-f]+)$', line)
            if m:
                picks.setdefault(int(m.group(1), 16), len(picks))
    return res


FULL = {'ax': 'eax', 'al': 'eax', 'ah': 'eax', 'bx': 'ebx', 'bl': 'ebx', 'bh': 'ebx', 'cx': 'ecx', 'cl': 'ecx',
        'ch': 'ecx', 'dx': 'edx', 'dl': 'edx', 'dh': 'edx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp', 'sp': 'esp'}
REGS = re.compile(r'\b(e?(?:ax|bx|cx|dx|si|di|bp|sp)|[abcd][lh])\b')
STACK_OPS = ('push', 'pop', '_epush', '_epop', 'call', 'sub esp', 'add esp', '_eret', 'ret')


def registers(text):
    return set(FULL.get(r, r) for r in REGS.findall(text))


def edge_kind(pred, node):
    """Why `node` waits for `pred`, read off the two instructions: a register they share (a value
    passed on, or a register one of them overwrites), memory (a store that a later load or store
    might touch), or the stack pointer / a call."""
    shared = registers(pred) & registers(node)
    if shared:
        return 'reg ' + '/'.join(sorted(shared))
    if pred.startswith(STACK_OPS) or node.startswith(STACK_OPS):
        return 'stack/call'
    if ('[' in pred or 'ptr' in pred) and ('[' in node or 'ptr' in node):
        return 'mem'
    return 'flags'


def edge_flags(fl):
    """The edge's own kind bits (edge +0x10): T true dependency (1), A anti (2), O output (4), C control
    point (0x80000: a call, label or the block's ends), V volatile order (0x2000); other bits in hex."""
    out = ''.join(c for bit, c in ((1, 'T'), (2, 'A'), (4, 'O'), (0x80000, 'C'), (0x2000, 'V')) if fl & bit)
    rest = fl & ~(1 | 2 | 4 | 0x80000 | 0x2000)
    return (' ' + out if out else '') + (' +%x' % rest if rest else '')


def report(txt, only=None, show_all=False):
    text = tuple_text(txt)
    shown = 0
    for bi, (sh, nodes, picks) in enumerate(blocks(txt)):
        real = [n for n in nodes if n['tup'] in text]
        if len(real) < 2 or (only is not None and bi != only):
            continue
        index = {n['node']: k for k, n in enumerate(real)}
        order = sorted(real, key=lambda n: picks.get(n['node'], 1 << 30))
        issued = {n['node']: k for k, n in enumerate(order)}
        moved = any(issued[n['node']] != k for k, n in enumerate(real))
        if not (moved or show_all or only is not None):
            continue
        preds = {}
        for n in real:
            for tgt, lat, ty in n['succ']:
                if tgt in index:
                    preds.setdefault(tgt, []).append((index[n['node']], lat, ty))
        first = text[real[0]['tup']][1]
        print('### scheduler block %d  (%d instructions, from source line %s)%s' % (
            bi, len(real), first or '?', '' if moved else '   [issued in IL order]'))
        print('   #  issued  pri       h  flags  instruction')
        for k, n in enumerate(real):
            t, ln = text[n['tup']]
            fl = ''.join(c for bit, c in ((1, 'C'), (2, 'B'), (4, 'M')) if n['fl'] & bit) or '.'
            w = ', '.join('%d (lat %d, %s%s)' % (p, lat, edge_kind(text[real[p]['tup']][0], t), edge_flags(ty))
                          for p, lat, ty in sorted(preds.get(n['node'], [])))
            mark = ' ' if issued[n['node']] == k else ('<' if issued[n['node']] < k else '>')
            print(' %3d %s %4d   0x%06x %2d  %-5s  %-58s%s%s' % (
                k, mark, issued[n['node']], n['pri'], n['h'], fl, t[:58],
                '  ; line %s' % ln if ln else '', '   <- ' + w if w else ''))
        print('')
        shown += 1
    if not shown:
        print('the scheduler issued every block of this function in IL order')


def main():
    argv = sys.argv[1:]
    src = next((a for a in argv if a.endswith('.cpp')), None)
    name = argv[argv.index('--name') + 1] if '--name' in argv else None
    if not src or not name:
        sys.exit(__doc__)
    only = int(argv[argv.index('--block') + 1]) if '--block' in argv else None
    txt = probe(os.path.abspath(src), name)
    report(txt, only, '--all' in argv)


if __name__ == '__main__':
    main()
