"""tools/versions/relink_pdb.py BUILD: links BUILD's objects again, as the build does, but with /debug /OPT:REF and
the outputs in BUILD/reccmp/ (OpenSHC.exe, OpenSHC.pdb, OpenSHC.map): the language presets link without /debug, and
reccmp needs a pdb. /debug alone would keep unreferenced functions; /OPT:REF drops them and folds identical ones
again. BUILD is a build folder of the source tree, e.g. build-ExtremeOriginalRussian; reccmp/exe/reccmp-build.yml
expects the outputs there."""
import io
import json
import os
import re
import subprocess
import sys

M = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
build = os.path.join(M, sys.argv[1])
presets = json.load(open(M + '/CMakePresets.json', encoding='utf-8-sig'))
for k, v in next(p['environment'] for p in presets['configurePresets'] if 'environment' in p).items():
    v = v.replace('${sourceDir}', M)
    os.environ[k] = v + ';' + os.environ.get(k, '') if k == 'PATH' else v
make = io.open(os.path.join(build, 'CMakeFiles', 'OpenSHC.exe.dir', 'build.make'), encoding='utf-8',
               errors='replace').read().split('\n')
i = [k for k, l in enumerate(make) if 'vs_link_exe' in l][0]
link, flags = make[i][make[i].index('-- ') + 3:make[i].index(' @<<')], make[i + 1]
out = os.path.join(build, 'reccmp')
os.makedirs(out, exist_ok=True)
for key, ext in (('out', 'exe'), ('implib', 'lib'), ('pdb', 'pdb'), ('MAP', 'map')):
    path = os.path.join(out, 'OpenSHC.' + ext)
    if re.search(r'/%s:\S+' % key, flags):
        flags = re.sub(r'/%s:\S+' % key, lambda m, k=key, p=path: '/%s:%s' % (k, p), flags)
    elif key == 'pdb':
        flags += ' /pdb:' + path
flags += ' /debug /OPT:REF'
r = subprocess.run(link + ' ' + flags.strip(), cwd=build, shell=True, capture_output=True, text=True, errors='replace')
print(r.stdout[-1500:], r.stderr[-1500:])
# the exe this link writes starts with 00 08 00 00 instead of the DOS signature (MZ, 90 00); put it back
exe = os.path.join(out, 'OpenSHC.exe')
data = bytearray(open(exe, 'rb').read())
if data[:2] != b'MZ':
    print('restoring the MZ signature (was %s)' % data[:4].hex())
    data[:4] = b'MZ\x90\x00'
    open(exe, 'wb').write(data)
print('exit', r.returncode, os.listdir(out))
sys.exit(r.returncode)
