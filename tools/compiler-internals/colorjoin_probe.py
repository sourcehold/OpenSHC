"""colorjoin_probe.py FILE.cpp --name FUNC : which stack colour every element joins (colorElemental 0x10beb760).

Run from the worktree root on a unit wrapper (unitqd leaves one in build-RelWithDebInfo/batch/unitqd/).
ColorStackElements walks the element list (slot_probe.py LIST) and calls colorElemental per element: it tries
the existing local colours from the newest backwards (REJ = interferes), joins the first that does not
(JOIN), else makes a new colour (NEW). A second pass without parameter colours runs for large frames.
Prints ELEM name wt, REJ colour (interferes), JOIN colour, NEW colour index."""
import os, sys, re
sys.path.insert(0, 'tools/compiler-internals')
import slot_probe as sp
src = sys.argv[1]; name = sys.argv[sys.argv.index('--name') + 1]
EQ, NL = sp.EQ, sp.NL
ENAME = ('r $t2=poi(@esp+4); .if (poi(@$t2) != 0) { .if (poi(poi(@$t2)+4) != 0) { da poi(poi(@$t2)+4)+1 L28 } .else { .printf '
         + EQ + '(temp)' + NL + EQ + ' } } .else { .printf ' + EQ + '(nosym)' + NL + EQ + ' }')
lines = ['sxe ld:c2', 'g',
         'bp1 0x10beb760 ".printf ' + EQ + 'ELEM %x wt=%d sz=%d ncol=%d npar=%d ' + EQ + ', poi(@esp+4), poi(poi(@esp+4)+0x38), poi(poi(@esp+4)+0x20), poi(0x10d0fa98), poi(0x10d0faa8); ' + ENAME + '; gc"',
         'bp2 0x10beb7e8 ".printf ' + EQ + '  REJ %d' + NL + EQ + ', @ebp; gc"',
         'bp3 0x10beb81b ".printf ' + EQ + '  JOIN %d' + NL + EQ + ', @ebp; gc"',
         'bp4 0x10beb7f6 ".printf ' + EQ + '  NEW %d' + NL + EQ + ', poi(0x10d0fa98); gc"',
         'bp5 0x10beaef0 ".printf ' + EQ + 'COLORSTACK' + NL + EQ + '; ' + sp.list_cmd() + '; gc"',
         'bp6 ' + sp.AFTER_SORT + ' "' + sp.dump_cmd('OUT') + '; gc"',
         'bd 1-6',
         'bp0 ' + sp.GLOBAL_REG_ALLOC + ' "' + sp.gate_for(name).replace('be 1-4', 'be 1-6').replace('bd 1-4', 'bd 1-6') + '"',
         'g', 'q', '']
txt = sp.run(lines, src, 'join-' + name)
for l in txt.splitlines():
    if re.match(r'^(ELEM|  REJ|  JOIN|  NEW|COLORSTACK|LIST|REC|FOUND)', l) or l.startswith('0'):
        print(l)
