"""Check that OpenSHC.exe runs the dynamic initializers of its globals in the original's order.

    python cmake/check-init-order.py ROOT MAP EXE

Called by CMakeLists.txt after OpenSHC.exe is linked. The original runs them in address order, and some depend on it
(docs/wiki/initialization-order.md). The address of each comes from the SYNTHETIC marker above its
"dynamic initializer for" line in src/OpenSHC. The linker's map file (MAP, written by /MAP) gives the bounds of the
initializer table, __xc_a and __xc_z, and the symbol and object file of every function; EXE gives the table's entries.
An entry that is an incremental-linking thunk (Debug builds) is followed to its function.

Exits 1 when two marked initializers run in the wrong order, and deletes EXE so that the next build links and checks
again. Initializers of our code without a marker are listed: the original's table has exactly its 305 marked ones
and four of the C++ runtime library, so these are initializers the original does not have. A build of a partial
source list is checked for the initializers it has.
"""
import io
import os
import re
import struct
import sys

MARKER = re.compile(r"^// SYNTHETIC: STRONGHOLDCRUSADER 0x([0-9A-Fa-f]+)\n// .*`dynamic initializer for '(.*)''$", re.M)
# map file symbol line: section:offset, name, address (Rva+Base), optional f / i flags, object file
SYMBOL = re.compile(r'^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$')


def marked_initializers(root):
    """{object file name: (original address, global's name)} for every file with a marked initializer."""
    found, where = {}, {}
    for directory, _, files in os.walk(os.path.join(root, 'src', 'OpenSHC')):
        for name in files:
            if not name.endswith('.cpp'):
                continue
            path = os.path.join(directory, name)
            matches = MARKER.findall(io.open(path, encoding='utf-8').read())
            if not matches:
                continue
            obj = name + '.obj'
            if obj in where:
                sys.exit('check-init-order: %s and %s both define initializers; their objects share a name'
                         % (where[obj], path))
            if len(matches) > 1:
                sys.exit('check-init-order: %s defines %d initializers; this check expects one per file'
                         % (path, len(matches)))
            where[obj] = path
            found[obj] = (int(matches[0][0], 16), matches[0][1])
    return found


def read_map(path):
    symbols = {}
    for line in io.open(path, encoding='latin-1'):
        match = SYMBOL.match(line)
        if match:
            symbols.setdefault(int(match.group(2), 16), (match.group(1), match.group(3)))
    return symbols


def read_table(exe, start, end):
    """The nonzero dwords between the table bounds, as virtual addresses, and a reader of bytes at an address."""
    data = io.open(exe, 'rb').read()
    pe = struct.unpack_from('<I', data, 0x3C)[0]
    count = struct.unpack_from('<H', data, pe + 6)[0]
    optional = struct.unpack_from('<H', data, pe + 20)[0]
    base = struct.unpack_from('<I', data, pe + 24 + 28)[0]
    sections = []
    for i in range(count):
        o = pe + 24 + optional + 40 * i
        size, rva, raw_size, raw = struct.unpack_from('<IIII', data, o + 8)
        sections.append((base + rva, max(size, raw_size), raw))

    def at(address, length):
        for va, size, raw in sections:
            if va <= address < va + size:
                return data[raw + address - va:raw + address - va + length]
        sys.exit('check-init-order: address 0x%08X is in no section of %s' % (address, exe))

    table = at(start, end - start)
    entries = [struct.unpack_from('<I', table, k)[0] for k in range(0, len(table), 4)]
    return [e for e in entries if e], at


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    root, map_file, exe = argv
    marked = marked_initializers(root)
    symbols = read_map(map_file)
    bounds = dict((name, address) for address, (name, _) in symbols.items() if name in ('___xc_a', '___xc_z'))
    if len(bounds) != 2:
        sys.exit('check-init-order: no ___xc_a / ___xc_z in %s' % map_file)
    entries, at = read_table(exe, bounds['___xc_a'], bounds['___xc_z'])

    order, unmarked = [], []
    for entry in entries:
        address = entry
        if address not in symbols and at(address, 1) == b'\xE9':  # an incremental-linking thunk: jmp rel32
            address = address + 5 + struct.unpack('<i', at(address + 1, 4))[0]
        name, obj = symbols.get(address, ('0x%08X' % address, '?'))
        if not name.startswith('??__E') or ':' in obj:
            continue  # the C and C++ runtime's own initializers, from objects in its libraries (LIB:OBJ)
        if obj in marked:
            order.append((marked[obj][0], marked[obj][1], obj))
        else:
            unmarked.append('%s (%s)' % (name, obj))

    wrong = [(a, b) for a, b in zip(order, order[1:]) if b[0] < a[0]]
    if unmarked:
        print('check-init-order: %d initializers are not in the original (no SYNTHETIC marker): %s'
              % (len(unmarked), ', '.join(unmarked)))
    if not wrong:
        print('check-init-order: %d of %d marked initializers, in the original\'s order'
              % (len(order), len(marked)))
        return 0
    for a, b in wrong:
        print("check-init-order: error: %s (0x%08X, %s) runs before %s (0x%08X, %s), the original's order is the "
              "other way round" % (a[1], a[0], a[2], b[1], b[0], b[2]))
    print('check-init-order: %d initializers out of order; see docs/wiki/initialization-order.md. %s is deleted so the '
          'next build links and checks again.' % (len(wrong), exe))
    os.remove(exe)
    return 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
