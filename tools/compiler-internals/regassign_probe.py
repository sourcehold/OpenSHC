"""Which scratch register every block-local temporary gets, and why: one line per `RegAssign` call of a function.

usage: regassign_probe.py FILE.cpp --name FUNC [--first-line N]

After global allocation, `RegSimpleAssignBody` (c2.dll 0x10bda210) walks the tuples in order and gives every
temporary that is not a colouring candidate a register through `RegAssign` (0x10bda7c0, regasg.c). Decoded:

1. **Preference.** The temporary's record has a preferred register at +0x30. When it is empty, RegAssign fills it
   for a copy-like tuple (opcodes 1, 0x11f, 0x125, 0x17f, 0x181, 0x189, 0x1fd) whose source is a register operand
   (the source's register), and for opcode 0x12 with a plain `[base]` memory operand (the base register). When
   the preferred register is free (`_RegMap[r] == 0`), available and not in conflict, the temporary takes it and
   **the rotation pointer does not move**.
2. **Rotation** (speed builds). `_NextIntPos` (0x10d0f854) points into `_IntPhysRegs`; the search starts there,
   wraps at the end of the first three entries (eax, ecx, edx), takes the first register that is free and not in
   the temporary's conflict set, and leaves the pointer behind the register it took. This is the "rotation" of
   msvc-backend.md. RegAssign is the only caller of `CmdSetNextPos`: the pointer is carried from block to block
   in tuple order.
3. Otherwise the first free register in list order, then a spill.

Output, one line per call, in tuple order:

    line <src line>  t<temp id>  op <opcode>  pref <reg or -> (preset: yes/no)  next <reg at the pointer>  ->  <reg>  via pref | rotation

`pref` is the preferred register as it stands after the call. `via pref` means the pointer was left alone (it
still shows the same `next` on the following line). Lines are offsets from the function's first line; give
`--first-line N` (the line of the opening brace) to print file lines. FILE may be a unit wrapper.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from slot_probe import EQ, NL, GLOBAL_REG_ALLOC, run, name_test

CALLS = [('0x10bda698', '0x10bda69d'), ('0x10bdcb4d', '0x10bdcb52')]   # call RegAssign / its return address
NEXT_INT_POS = '0x10d0f854'
REG_SYM = '0x10d09f70'                                                  # _RegSym, 0x60 bytes per register
REGS = {0: '-', 1: 'eax', 2: 'ecx', 3: 'edx', 4: 'ebx', 5: 'esp', 6: 'ebp', 7: 'esi', 8: 'edi'}


def probe(src, name):
    gate = ('r $t7=poi(poi(@eax)+4); ' + name_test(name) + '; .if (@$t6 != 0) { .printf ' + EQ + 'FOUND' + NL +
            EQ + '; be 1-4 } .else { bd 1-4 }')
    lines = ['sxe ld:c2', 'g']
    n = 1
    for call, ret in CALLS:
        # at the call: [esp] = the operand, [esp+4] = the tuple; the temporary's record is [operand+0x1c]
        lines.append('bp%d %s "r $t3=poi(@esp); r $t4=poi(@esp+4); r $t5=poi(@$t3+0x1c); r $t8=poi(@$t5+0x30); '
                     '.printf %sRA line=%%d temp=%%d op=%%x preset=%%d next=%%d%s%s, wo(@$t4+0x14), poi(@$t5+0x1c), '
                     'poi(@$t4+4), (@$t8 != 0), poi(poi(%s)); gc"' % (n, call, EQ, NL, EQ, NEXT_INT_POS))
        n += 1
        lines.append('bp%d %s "r $t8=poi(@$t5+0x30); r $t9=0; .if (@$t8 != 0) { r $t9=poi(@$t8+0x1c) }; '
                     '.printf %sRD reg=%%d pref=%%d next=%%d%s%s, (@eax-%s)/0x60, @$t9, poi(poi(%s)); gc"'
                     % (n, ret, EQ, NL, EQ, REG_SYM, NEXT_INT_POS))
        n += 1
    lines += ['bd 1-4', 'bp0 ' + GLOBAL_REG_ALLOC + ' "' + gate + '; gc"', 'g', 'q', '']
    return run(lines, src, 'regassign-%s-%s' % (os.path.basename(src)[:-4], name))


def main():
    argv = [a for a in sys.argv[1:] if not a.startswith('--')]
    name = None
    first = 0
    for i, a in enumerate(sys.argv):
        if a == '--name' and i + 1 < len(sys.argv):
            name = sys.argv[i + 1]
            argv = [x for x in argv if x != name]
        if a == '--first-line' and i + 1 < len(sys.argv):
            first = int(sys.argv[i + 1])
            argv = [x for x in argv if x != sys.argv[i + 1]]
    if not argv or not name:
        sys.exit(__doc__)
    txt = probe(argv[0], name)
    pending = None
    for line in txt.splitlines():
        line = line.strip()
        m = re.match(r'RA line=(\d+) temp=(\d+) op=(\w+) preset=(\d+) next=(\d+)', line)
        if m:
            pending = m.groups()
            continue
        m = re.match(r'RD reg=(\d+) pref=(\d+) next=(\d+)', line)
        if m and pending:
            ln, temp, op, preset, nxt = pending
            reg, pref, after = (int(x) for x in m.groups())
            via = 'pref' if int(nxt) == after and pref == reg else 'rotation'
            print('line %4d  t%-5s op %-4s pref %-3s (preset: %s)  next %-3s ->  %-3s via %s' % (
                int(ln) + first, temp, op, REGS.get(pref, pref), 'yes' if preset == '1' else 'no',
                REGS.get(int(nxt), nxt), REGS.get(reg, reg), via))
            pending = None


if __name__ == '__main__':
    main()
