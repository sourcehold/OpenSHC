"""Create a Microsoft short-format import library from an export list.

usage: make-import-lib.py EXPORTS DLL OUT.lib

EXPORTS has one export per line, "<hint> <name>", the name as the DLL exports it. The hint is the name's index in
the DLL's export name table, which is what the original's import table holds.

lib.exe /DEF writes the library. A stdcall export the DLL keeps decorated (_Name@N) cannot be written in a .def
file: "Name@N" gives the right symbol (_Name@N) but imports "Name@N", and "_Name@N" gives the symbol __Name@N. So
those are written as "Name@N" and each import object's name type is then set to IMPORT_OBJECT_NAME, which imports
the symbol name itself. The hints are set the same way. Both are fields of the import object header, so the archive
stays as lib.exe wrote it.

Unlike dlltool's long-format members, a short import object only gets its jmp thunk when the code calls the
function without __declspec(dllimport), and /OPT:REF keeps its address table entry.
"""
import os
import re
import struct
import subprocess
import sys
import tempfile

IMPORT_OBJECT_NAME = 1

exports_path, dll, out = sys.argv[1:4]
root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
lib_exe = os.path.join(root, 'MSVC1400-SP1', 'VC', 'bin', 'lib.exe')

exports = []
for line in open(exports_path, encoding='utf-8'):
    if line.strip():
        hint, name = line.split()
        exports.append((int(hint), name))

stdcall = re.compile(r'_(\w+@\d+)$')
with tempfile.TemporaryDirectory() as tmp:
    def_path = os.path.join(tmp, 'exports.def')
    with open(def_path, 'w', newline='\r\n') as f:
        f.write('LIBRARY %s\nEXPORTS\n' % dll)
        for _, name in exports:
            m = stdcall.match(name)
            f.write('    %s\n' % (m.group(1) if m else name))
    env = dict(os.environ)
    env['PATH'] = os.path.join(root, 'MSVC1400-SP1', 'Common7', 'IDE') + os.pathsep + env['PATH']
    subprocess.check_call([lib_exe, '/nologo', '/machine:x86', '/def:' + def_path, '/out:' + out], env=env,
                          stdout=subprocess.DEVNULL)
    # lib.exe also writes an export file next to the library
    exp = os.path.splitext(out)[0] + '.exp'
    if os.path.exists(exp):
        os.remove(exp)

hints = dict((name, hint) for hint, name in exports)
data = bytearray(open(out, 'rb').read())
assert data[:8] == b'!<arch>\n'
pos, patched = 8, 0
while pos < len(data):
    size = int(data[pos + 48:pos + 58].decode().strip())
    body = pos + 60
    if data[body:body + 4] == b'\0\0\xff\xff':
        symbol = data[body + 20:data.index(b'\0', body + 20)].decode()
        typ = struct.unpack_from('<H', data, body + 18)[0]
        if stdcall.match(symbol):
            typ = (typ & ~(7 << 2)) | (IMPORT_OBJECT_NAME << 2)
            name = symbol
        else:
            name = [n for n in hints if n.lstrip('_') == symbol.lstrip('_')][0]
        struct.pack_into('<HH', data, body + 16, hints[name], typ)
        patched += 1
    pos = body + size + (size & 1)
assert patched == len(exports), (patched, len(exports))
open(out, 'wb').write(data)
