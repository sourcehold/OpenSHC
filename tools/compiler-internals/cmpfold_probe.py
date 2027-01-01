"""cmpfold_probe.py FILE.cpp --name FUNC: trace c2's jump threading (GoptConstantFoldCompareBlk) for one function.

The global optimiser calls GoptConstantFoldCompareBlk (0x10b55460) at the end of every block P it optimises
(from GoptOptimizeBlock, last argument 1) and once more per block afterwards (from GlobalOptimize, last
argument 0). For each successor S of P it looks for the next compare (GoptFindNextCompareInstr walks through
empty blocks and up to ten gotos) and redirects P's edge past that compare when the outcome is known at the end
of P. Two sources of knowledge:

  copy   the compare's operands have a known value in the optimiser's hash at the end of P
         (GoptCopyPropagation succeeds, GoptIntCmpEval decides) - only with last argument 1
  same   P itself ends in a conditional branch on a compare with the same two operands

Prints one line per event, with source lines: FOLD P=<last line of P> mode=<1|0>, EVAL (copy knowledge used),
REDIRECT cmp=<line of the compare that is skipped>.
"""
import os, re, sys
sys.path.insert(0, 'tools/compiler-internals')
import slot_probe, tuple_dump as td
from slot_probe import EQ, NL, run

LASTLINE = 'poi(poi(poi(poi(@esp+4)+0x20)+0x10)+0x14)&0xffff'     # block+0x20 end tuple, +0x10 prev, +0x14 line offset
EV = [
    ('FOLD',     '0x10b55460', 'P=%d first=%d mode=%d|' + LASTLINE + ', poi(poi(poi(poi(@esp+4)+0x1c))+0x14)&0xffff, poi(@esp+0xc)'),
    ('EVAL',     '0x10b538e0', ''),
    ('  assertion lookup (GoptDetermineCondition)', '0x10b51400', ''),
    ('  initial value lookup (GoptFindCopyInitValue)', '0x10b52320', ''),
    ('REDIRECT', '0x10b55b20', 'cmp=%d taken=%x|poi(poi(@esp+0xc)+0x14)&0xffff, poi(@esp+0x10)'),
]
src = os.path.abspath(next(a for a in sys.argv[1:] if a.endswith('.cpp')))
name = sys.argv[sys.argv.index('--name') + 1]
n = len(EV)
gate = ('r $t7=poi(poi(@eax)+4); ' + slot_probe.name_test(name) + '; .if (@$t6 != 0) { .printf '
        + EQ + 'FOUND' + NL + EQ + '; be 1-%d } .else { bd 1-%d }' % (n, n))
lines = ['sxe ld:c2', 'g']
for i, (label, addr, extra) in enumerate(EV, start=1):
    if extra:
        fmt, args = extra.split('|')
        lines.append('bp%d %s ".printf %sEV %s %s%s%s, %s; gc"' % (i, addr, EQ, label, fmt, NL, EQ, args))
    else:
        lines.append('bp%d %s ".printf %sEV %s%s%s; gc"' % (i, addr, EQ, label, NL, EQ))
lines += ['bd 1-%d' % n, 'bp0 ' + td.INITIAL + ' "' + gate + '; gc"', 'g', 'q', '']
txt = run(lines, src, 'cmpfold-%s' % name)
if 'FOUND' not in txt:
    sys.exit('function not seen')
for m in re.finditer(r'^EV (.*)$', txt, re.M):
    print(m.group(1))
