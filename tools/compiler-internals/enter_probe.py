"""Which spilled candidates get an enter-load (a reload at a block boundary), in which order, for one function.

usage: enter_probe.py FILE.cpp --name FUNC [--shift N]

Breaks on `CmdInsertEnter` (0x10c235c0), gated to FUNC's GlobalRegAlloc as color_probe.py is, and prints one line
per inserted load:  ENTER num=<+0x1c candidate number> id=<+0x44 symbol id> N=<name>.
Built for spawnInvasionEventAttackWave (msvc-backend.md, "Pass 3"): colouring is identical at shifts 0 and 44,
only the two latch reloads trade places, and they follow the candidate numbers.
"""
import os
import re
import shutil
import sys

import c2base
from slot_probe import EQ, NL, GLOBAL_REG_ALLOC, run, name_test

CMD_INSERT_ENTER = '0x10c235c0'


def main():
    src = os.path.abspath(sys.argv[1])
    name = sys.argv[sys.argv.index('--name') + 1]
    shift = int(sys.argv[sys.argv.index('--shift') + 1]) if '--shift' in sys.argv else 0
    target = src
    if shift:
        target = src[:-4] + '__enterpad%d.cpp' % shift
        pad = ''.join('typedef short EnterPad%d;\n' % i for i in range(shift))
        open(target, 'w', encoding='utf-8', newline='').write(pad + open(src, encoding='utf-8', newline='').read())
    # the candidate is the third argument (__fastcall: ecx, edx, then the stack)
    show = ('r $t2=poi(@esp+4); .printf ' + EQ + 'ENTER num=%x id=%x from=%x ' + EQ + ', poi(@$t2+0x1c), poi(@$t2+0x44), poi(@esp)-@$t19+0x10b00000; '
            'r $t4=poi(@$t2); .if (@$t4 != 0) { .if (poi(@$t4) != 0) { .if (poi(poi(@$t4)+4) != 0) { '
            '.printf ' + EQ + 'N=%ma' + EQ + ', poi(poi(@$t4)+4)+1 } } }; .printf ' + EQ + NL + EQ + '; gc')
    gate = ('r $t7=poi(poi(@eax)+4); ' + name_test(name) + '; .if (@$t6 != 0) { .printf ' + EQ + 'FOUND' + NL + EQ +
            '; be 1 } .else { bd 1 }; gc')
    lines = ['sxe ld:c2', 'g', 'bp1 ' + CMD_INSERT_ENTER + ' "' + show + '"', 'bd 1',
             'bp0 ' + GLOBAL_REG_ALLOC + ' "' + gate + '"', 'g', 'q', '']
    try:
        txt = run(lines, target, 'enter-%s-%d' % (name, shift))
    finally:
        if target != src:
            os.remove(target)
    for line in txt.splitlines():
        if line.startswith(('ENTER', 'FOUND')):
            print(line)


if __name__ == '__main__':
    main()
