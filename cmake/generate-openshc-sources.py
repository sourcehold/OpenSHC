"""Generate cmake/openshc-sources.txt, the explicit list of the .cpp files CMake builds.

    python cmake/generate-openshc-sources.py            write cmake/openshc-sources.txt
    python cmake/generate-openshc-sources.py --check    exit 1 if the committed file differs from what would be
                                                        generated (nothing is written)
    options: --out FILE    write (or check) FILE instead of cmake/openshc-sources.txt

Lists every src/OpenSHC/**/*.cpp, one path per line relative to the repository root, in link order: the order of
the lowest address among each file's markers (FUNCTION, SYNTHETIC, STUB, ...), so the linker lays the functions out
in the original's order. A FOLDED marker names the one address the original's linker kept for several identical
functions (an empty destructor beside a constructor is folded into Global::DoNothing), which says nothing about where
the rest of the file lies, so it only counts in a file that has no other marker. Files without a marker, the
definitions of globals, go last in path order. LIBRARY_SOURCES are not listed: CMakeLists.txt builds them into
libraries, as the original's code from a library comes after the game's.

The order also keeps the dynamic initializers of the globals in the original's order, which matters: initializers
run in link order, and later ones use what earlier ones set up (GameSynchronyState's constructor fills the face
bitmaps that DAT_TextureRenderCoreObject's constructor allocates). The files under Global/Init that define them each
carry the initializer's SYNTHETIC marker. docs/wiki/initialization-order.md has the details, also for other compilers.

The output depends only on the source tree, so running the script twice gives a byte-identical file.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE_DIR = 'src/OpenSHC'
MARKER = re.compile(r'^\s*// [A-Z]+: STRONGHOLDCRUSADER 0x([0-9A-Fa-f]+)( FOLDED)?', re.M)
# Miles' MSS_auto_cleanup and its atexit function, which the original takes from mss32.lib (CMakeLists.txt: mssauto)
LIBRARY_SOURCES = {'src/OpenSHC/Audio/mss/RegisterMilesAILShutdown.cpp', 'src/OpenSHC/Audio/mss/AIL_shutdown_proxy.cpp'}
# Files whose place the markers do not give: (address, rank), where files of the same address go by rank (0 for all
# others). OS.cpp and OSAfterWrite.cpp have no code, only the runtime functions the game calls, each an /include: in the
# original's address order. Listed at the original's first caller of one of them (MenuView_MainMenu_DoEveryFrame), the
# runtime takes them in that order after the maths helpers the code before needs, as the original has them. By their
# LIBRARY markers they would come after all the game's code, and the runtime would take them later and among the rest.
# The files of unused functions (docs/wiki/import-order.md) go where the original's linker met their imports.
LINK_PLACE = {
    'src/OpenSHC/OS/OS.cpp': (0x00424DA0, -3),
    'src/OpenSHC/OS/UnusedImports.cpp': (0x00424DA0, -2),
    'src/OpenSHC/OS/OSAfterWrite.cpp': (0x00424DA0, -1),
    'src/OpenSHC/UI/Drawing/UnusedUser32Call.cpp': (0x00467B40, 1),
}


def find_sources():
    sources = []
    for directory, _, files in os.walk(os.path.join(ROOT, SOURCE_DIR)):
        for name in files:
            if name.endswith('.cpp'):
                sources.append(os.path.relpath(os.path.join(directory, name), ROOT).replace(os.sep, '/'))
    return sorted(source for source in sources if source not in LIBRARY_SOURCES)


def address_key(source):
    """The lowest marker address of the file (its LINK_PLACE if it has one), after every address when it has none;
    ties in path order."""
    if source in LINK_PLACE:
        return LINK_PLACE[source] + (source,)
    with open(os.path.join(ROOT, source), encoding='utf-8') as f:
        markers = MARKER.findall(f.read())
    addresses = [int(a, 16) for a, folded in markers if not folded] or [int(a, 16) for a, folded in markers]
    return (min(addresses) if addresses else 1 << 32, 0, source)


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

    text = ''.join(source + '\n' for source in sorted(find_sources(), key=address_key))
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
