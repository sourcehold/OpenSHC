"""Which copy of a common tail survives: every FgDoCommonTailMerge attempt of one function, with source lines.

usage: tailmerge_probe.py FILE.cpp --name FUNC [--first-line N]

`FgTryCommonTailMerge` (c2.dll 0x10b306c0, late flow opts, after register allocation) takes one label, walks
the jumps that reach it in the order of the label's reference list, and for the first usable one (A) tries every
later one (B) with `FgDoCommonTailMerge(B, A)` (0x10b307e0). When the instructions before the two jumps match,
one copy is cut to a jump into the other. A keeps its copy unless the routine swaps the two (`SWAP`), so the
order of that list decides where the shared code ends up - and with it where the code *after* the label is laid
out, when that code has no fall-through predecessor (msvc-backend.md, "Which copy of a common tail survives").

Output, one line per attempt:

    TRY keep=<line> cut=<line>   MERGED | MERGED SWAP | declined

The lines are those of the two jump tuples (the `break`, `return`, or the last statement of an arm). They are
offsets from the function's first line; give `--first-line N` (the line of the function's opening brace in
FILE) to print file lines. FILE may be a unit wrapper (`build-*/batch/unitqd/u_*.cpp`): the offsets are then
still relative to the function's own first line.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from slot_probe import EQ, NL, GLOBAL_REG_ALLOC, run, name_test

ENTRY = '0x10b307e0'      # @FgDoCommonTailMerge@20: ecx = B's jump tuple, edx = A's, [esp+8] = &swapped
MERGED = '0x10b30d73'     # mov eax, 1
DECLINED = '0x10b30833'   # xor eax, eax


def probe(src, name):
    gate = ('r $t7=poi(poi(@eax)+4); ' + name_test(name) + '; .if (@$t6 != 0) { .printf ' + EQ + 'FOUND' + NL +
            EQ + '; be 1-3 } .else { bd 1-3 }')
    lines = ['sxe ld:c2', 'g',
             'bp1 ' + ENTRY + ' "r $t3=poi(@esp+8); .printf ' + EQ + 'TRY keep=%d cut=%d' + NL + EQ +
             ', wo(@edx+0x14), wo(@ecx+0x14); gc"',
             'bp2 ' + MERGED + ' ".printf ' + EQ + 'RET 1 %d' + NL + EQ + ', poi(@$t3); gc"',
             'bp3 ' + DECLINED + ' ".printf ' + EQ + 'RET 0 0' + NL + EQ + '; gc"',
             'bd 1-3', 'bp0 ' + GLOBAL_REG_ALLOC + ' "' + gate + '; gc"', 'g', 'q', '']
    return run(lines, src, 'tailmerge-%s-%s' % (os.path.basename(src)[:-4], name))


def main():
    argv = [a for a in sys.argv[1:] if not a.startswith('--')]
    name = None
    first = None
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
        m = re.match(r'TRY keep=(\d+) cut=(\d+)', line)
        if m:
            if pending:
                print(pending + '   ?')
            keep, cut = int(m.group(1)), int(m.group(2))
            if first is not None:
                keep, cut = keep + first, cut + first
            pending = 'TRY keep=%d cut=%d' % (keep, cut)
            continue
        m = re.match(r'RET (\d+) (\d+)', line)
        if m and pending:
            result = 'declined' if m.group(1) == '0' else 'MERGED SWAP' if m.group(2) != '0' else 'MERGED'
            print(pending + '   ' + result)
            pending = None
    if pending:
        print(pending + '   ?')


if __name__ == '__main__':
    main()
