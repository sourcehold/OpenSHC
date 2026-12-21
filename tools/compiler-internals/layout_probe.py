"""Compile a probe .cpp with the project's flags and print where each block of each function landed.

usage: layout_probe.py FILE.cpp [NAME ...]          every function (or those whose symbol contains NAME)
       layout_probe.py FILE.cpp [NAME ...] --flow   only branches, compares, returns, calls and symbol references

Why: block order is decided once, by `FgDFOReorderLoopRecog` before the global optimiser runs, and
then only moved by the late tail merges and `FgCodeMotion` (msvc-backend.md, "Block layout"). Whether
a source form puts an arm after the join or keeps it inline is quickest to settle on a stripped-down
copy of the function: write the candidate forms as separate functions in one file, with distinct
tables or constants per arm so each body can be recognised, and read the order off this listing.
`tuple_dump.py --at prelower` shows the order straight after the reorder, `--at final,preencode`
the effect of the late passes.

The file is compiled without /GL using the first OpenSHC compile command in compile_commands.json
(as slot_probe.py does), so the code is what the project build produces for the same source. The
object is disassembled with capstone; relocations are printed as the symbol they refer to, and
every branch target is marked with `>` so the blocks stand out.
"""

import os
import struct
import subprocess
import sys

import capstone

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.environ.setdefault('OPENSHC_PROBE_GL', '0')
import slot_probe  # noqa: E402


def compile_object(src):
    tag = 'layout_' + os.path.splitext(os.path.basename(src))[0]
    cmd, cwd = slot_probe.compile_command(src, tag)
    r = subprocess.run(cmd, cwd=cwd, env=slot_probe._env(), capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout[-3000:])
    return os.path.join(str(slot_probe.out), tag + '.obj')


def read_coff(path):
    data = open(path, 'rb').read()
    _, nsec, _, symptr, nsym, opt, _ = struct.unpack_from('<HHIIIHH', data, 0)
    sections = []
    for k in range(nsec):
        off = 20 + opt + 40 * k
        size, ptr, relptr, _, nrel = struct.unpack_from('<IIIIH', data, off + 16)
        sections.append((size, ptr, relptr, nrel))
    strtab = symptr + nsym * 18
    names, functions = {}, {}
    k = 0
    while k < nsym:
        off = symptr + 18 * k
        raw = data[off:off + 8]
        if raw[:4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', raw, 4)[0]
            name = data[so:data.index(b'\0', so)].decode('latin1')
        else:
            name = raw.rstrip(b'\0').decode('latin1')
        value, section, typ, cls, naux = struct.unpack_from('<IhHBB', data, off + 8)
        names[k] = name
        if typ == 0x20 and section > 0 and cls == 2:
            functions.setdefault(section, []).append((value, name))
        k += 1 + naux
    return data, sections, names, functions


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    flow = '--flow' in sys.argv
    if not args:
        sys.exit(__doc__)
    data, sections, names, functions = read_coff(compile_object(os.path.abspath(args[0])))
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for section, entries in sorted(functions.items()):
        size, ptr, relptr, nrel = sections[section - 1]
        relocs = {}
        for r in range(nrel):
            va, si, _ = struct.unpack_from('<IIH', data, relptr + 10 * r)
            relocs[va] = names.get(si, '?')
        code = data[ptr:ptr + size]
        for start, name in entries:
            if args[1:] and not any(n in name for n in args[1:]):
                continue
            insns = list(md.disasm(code, 0))
            targets = set()
            for i in insns:
                if (i.mnemonic.startswith('j')) and i.op_str.startswith('0x'):
                    targets.add(int(i.op_str, 16))
            print('=== ' + name)
            for i in insns:
                refs = [relocs[a] for a in range(i.address, i.address + i.size) if a in relocs]
                if flow and not (i.mnemonic.startswith('j') or i.mnemonic in ('ret', 'call', 'cmp', 'test') or refs):
                    continue
                print('%s%4x  %-6s %s%s' % ('>' if i.address in targets else ' ', i.address, i.mnemonic, i.op_str,
                                           ('    ; ' + ', '.join(refs)) if refs else ''))


if __name__ == '__main__':
    main()
