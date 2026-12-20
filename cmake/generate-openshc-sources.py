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
# OS.cpp has no code, only the runtime functions the game calls, each an /include: in the original's address order.
# Listed at the original's first caller of one of them (MenuView_MainMenu_DoEveryFrame), the runtime takes them in
# that order after the maths helpers the code before needs, as the original has them. By its LIBRARY markers it would
# come after all the game's code, and the runtime would take them later and among the rest.
# The five functions of unit_009 that use std::string and the file streams go right after TestOSVersion, where the
# unit's std code starts in the original (0x0046F650). cl emits the std code they instantiate after the own functions
# of each call-depth level, in an order that follows these users; of their 120 orders this one (an address each)
# puts the most of unit_009 in the original's order.
LINK_ADDRESS = {
    'src/OpenSHC/OS/OS.cpp': 0x00424DA0,
    'src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp': 0x0046F650,
    'src/OpenSHC/IO/ResourceManager/resolveResourceFileName.cpp': 0x0046F651,
    'src/OpenSHC/IO/ResourceManager/paths.cpp': 0x0046F652,
    'src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp': 0x0046F653,
    'src/OpenSHC/IO/FilePackager/unpackAIVFile.cpp': 0x0046F654,
}


def find_sources():
    sources = []
    for directory, _, files in os.walk(os.path.join(ROOT, SOURCE_DIR)):
        for name in files:
            if name.endswith('.cpp'):
                sources.append(os.path.relpath(os.path.join(directory, name), ROOT).replace(os.sep, '/'))
    return sorted(source for source in sources if source not in LIBRARY_SOURCES)


def address_key(source):
    """The lowest marker address of the file (its LINK_ADDRESS if it has one), after every address when it has none;
    ties in path order."""
    if source in LINK_ADDRESS:
        return (LINK_ADDRESS[source], source)
    with open(os.path.join(ROOT, source), encoding='utf-8') as f:
        markers = MARKER.findall(f.read())
    addresses = [int(a, 16) for a, folded in markers if not folded] or [int(a, 16) for a, folded in markers]
    return (min(addresses) if addresses else 1 << 32, source)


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
