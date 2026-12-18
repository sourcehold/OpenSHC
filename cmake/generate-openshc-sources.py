"""Generate cmake/openshc-sources.txt, the explicit list of the .cpp files CMake builds.

    python cmake/generate-openshc-sources.py            write cmake/openshc-sources.txt
    python cmake/generate-openshc-sources.py --check    exit 1 if the committed file differs from what would be
                                                        generated (nothing is written)
    options: --out FILE    write (or check) FILE instead of cmake/openshc-sources.txt

Lists every src/OpenSHC/**/*.cpp, one path per line relative to the repository root, in link order:
  - all files in path order (byte order);
  - except the files under src/OpenSHC/Global/Init. The original runs the dynamic initializers of its globals in
    address order, and later ones use what earlier ones set up: GameSynchronyState's constructor fills the face
    bitmaps that DAT_TextureRenderCoreObject's constructor allocates. Initializers run in link order, so these files
    are ordered by their first SYNTHETIC marker (the dynamic initializer) instead of by path; files without one go
    last. Together they take the place of the first of them, so the rest of the order stays as it was.

The output depends only on the source tree, so running the script twice gives a byte-identical file.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE_DIR = 'src/OpenSHC'
INIT_DIR = 'src/OpenSHC/Global/Init/'
SYNTHETIC = re.compile(r'^// SYNTHETIC: STRONGHOLDCRUSADER 0x([0-9A-Fa-f]+)')


def find_sources():
    sources = []
    for directory, _, files in os.walk(os.path.join(ROOT, SOURCE_DIR)):
        for name in files:
            if name.endswith('.cpp'):
                sources.append(os.path.relpath(os.path.join(directory, name), ROOT).replace(os.sep, '/'))
    return sorted(sources)


def init_key(source):
    """The address of the first SYNTHETIC marker, upper case, or FFFFFFFF without one."""
    with open(os.path.join(ROOT, source), encoding='utf-8') as f:
        for line in f:
            match = SYNTHETIC.match(line)
            if match:
                return match.group(1).upper()
    return 'FFFFFFFF'


def order_sources(sources):
    init = sorted(source for source in sources if source.startswith(INIT_DIR))
    init.sort(key=lambda source: init_key(source) + '|' + source)
    ordered = []
    for source in sources:
        if not source.startswith(INIT_DIR):
            ordered.append(source)
        elif init:
            ordered.extend(init)
            init = []
    return ordered


def main(argv):
    out = os.path.join(ROOT, 'cmake', 'openshc-sources.txt')
    check = False
    args = list(argv)
    while args:
        arg = args.pop(0)
        if arg == '--check':
            check = True
        elif arg == '--out' and args:
            out = args.pop(0)
        else:
            print(__doc__)
            return 2

    text = ''.join(source + '\n' for source in order_sources(find_sources()))
    if not check:
        with open(out, 'w', encoding='utf-8', newline='\n') as f:
            f.write(text)
        print('wrote %d sources to %s' % (text.count('\n'), out))
        return 0

    try:
        with open(out, encoding='utf-8', newline='') as f:
            current = f.read()
    except OSError:
        current = ''
    if current == text:
        return 0
    listed = set(current.split())
    found = set(text.split())
    for source in sorted(found - listed):
        print('not listed: %s' % source)
    for source in sorted(listed - found):
        print('listed but missing: %s' % source)
    if listed == found:
        print('the order differs')
    name = os.path.relpath(out, ROOT).replace(os.sep, '/')
    print('%s is out of date; run python cmake/generate-openshc-sources.py' % name)
    return 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
