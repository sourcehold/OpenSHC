"""shrinkwrap_probe.py FILE.cpp --name FUNC: trace c2's shrink-wrap pass (MscShrinkWrap) for one function."""
import os, re, sys
sys.path.insert(0, 'tools/compiler-internals')
import c2base, slot_probe, tuple_dump as td
from slot_probe import EQ, NL, out, run
EV = [
 ('MdmCanShrinkWrap entry',            '0x10c54fe0', ''),
 ('MscShrinkWrap entry',               '0x10b9fdc0', ''),
 ('  early return (exit block flag / no callee-saved used)', '0x10b9fdfa', 'mask=%x exitflag=%x|poi(0x10d19458), poi(poi(poi(@ebp+8)+4)+0x18)&0xff'),
 ('  proceeds, register mask',         '0x10b9feaa', 'mask=%x (10 ebx, 40 ebp, 80 esi, 100 edi)|poi(0x10d19458)'),
 ('  common exit (also the asm-block bail out)',             '0x10ba07f3', ''),
 ('MscSWGatherLiveness returns',       '0x10ba0850', ''),
 ('MscSaveLocationsDontReachExit',     '0x10ba0c20', ''),
 ('MscExpandSaveLoc',                  '0x10ba0b40', ''),
 ('MscExpandRestoreLoc',               '0x10ba0c90', ''),
 ('MscSWRestoreAtEndOfBlock',          '0x10ba1ef0', ''),
 ('MdmGenRegSave',                     '0x10c557e0', ''),
 ('MdmGenRegRestore',                  '0x10c558e0', ''),
 ('SaveCallees',                       '0x10c55660', ''),
 ('RestoreCallees',                    '0x10c55720', ''),
]
src = os.path.abspath(next(a for a in sys.argv[1:] if a.endswith('.cpp'))); name = sys.argv[sys.argv.index('--name') + 1]
n = len(EV)
gate = ('r $t7=poi(poi(@eax)+4); ' + slot_probe.name_test(name) + '; .if (@$t6 != 0) { r $t9=@eax; .printf '
        + EQ + 'FOUND' + NL + EQ + '; be 1-%d } .else { r $t9=0; bd 1-%d }' % (n, n))
lines = ['sxe ld:c2', 'g']
for i, (label, addr, extra) in enumerate(EV, start=1):
    if extra:
        fmt, args = extra.split('|')
        lines.append('bp%d %s ".printf %sEV %d %s%s%s, %s; gc"' % (i, addr, EQ, i, fmt, NL, EQ, args))
    else:
        lines.append('bp%d %s ".printf %sEV %d%s%s; gc"' % (i, addr, EQ, i, NL, EQ))
lines += ['bd 1-%d' % n, 'bp0 ' + td.INITIAL + ' "' + gate + '; gc"', 'g', 'q', '']
txt = run(lines, src, 'sw-%s' % name)
if 'FOUND' not in txt: sys.exit('function not seen')
for m in re.finditer(r'^EV (\d+)(.*)$', txt, re.M):
    print('%-58s%s' % (EV[int(m.group(1)) - 1][0], m.group(2)))
