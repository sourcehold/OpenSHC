"""Build lib/pklib.lib from dependencies/pklib/*.c with Visual C++ 2.0, the compiler of the original's pklib.

usage: make-pklib.py MSVC20_DIR [OUT.lib]

MSVC20_DIR is a Visual C++ 2.0 installation (the folder holding bin/cl.exe, bin/c1.exe, bin/c2.exe, bin/lib.exe).
OUT.lib defaults to lib/pklib.lib next to this script.

Each file is compiled with "cl /O2 /Zl". /Zl leaves out the -defaultlib:LIBC and -defaultlib:OLDNAMES directives,
which the game's link does not want; the code is the same without it. lib.exe stores the members in reverse
(explode, implode, crc32), but the game's link still places them as the original has them: crc32, implode, explode.
Two runs differ only in the timestamps lib.exe and cl.exe write, also between checkouts in different folders.
"""
import os
import shutil
import subprocess
import sys
import tempfile

SOURCES = ['crc32.c', 'implode.c', 'explode.c']

msvc, = sys.argv[1:2]
here = os.path.dirname(os.path.abspath(__file__))
out = os.path.abspath(sys.argv[2]) if len(sys.argv) > 2 else os.path.join(here, 'lib', 'pklib.lib')
src_dir = os.path.join(os.path.dirname(here), 'pklib')
bin_dir = os.path.join(os.path.abspath(msvc), 'bin')

env = dict(os.environ)
env['PATH'] = bin_dir + os.pathsep + os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'System32')
env['INCLUDE'] = src_dir
env['LIB'] = ''
for name in ('CL', '_CL_', 'LINK', '_LINK_'):
    env.pop(name, None)

with tempfile.TemporaryDirectory() as tmp:
    objs = []
    for src in SOURCES:
        obj = os.path.splitext(src)[0] + '.obj'
        # Compiled from the source folder by its bare name, which is what the object's .file symbol keeps; a full
        # path would make the library depend on where the checkout is.
        subprocess.check_call([os.path.join(bin_dir, 'cl.exe'), '/nologo', '/c', '/O2', '/Zl',
                               '/Fo' + os.path.join(tmp, obj), src], env=env, cwd=src_dir)
        objs.append(obj)
    subprocess.check_call([os.path.join(bin_dir, 'lib.exe'), '/nologo', '/out:pklib.lib'] + objs, env=env, cwd=tmp)
    shutil.copyfile(os.path.join(tmp, 'pklib.lib'), out)
print('wrote', out)
