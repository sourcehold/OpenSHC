"""Generate cmake/openshc-sources.txt, the explicit list of the .cpp files CMake builds.

    python cmake/generate-openshc-sources.py            write cmake/openshc-sources.txt
    python cmake/generate-openshc-sources.py --check    exit 1 if the committed file differs from what would be
                                                        generated (nothing is written)
    options: --out FILE    write (or check) FILE instead of cmake/openshc-sources.txt
             --extreme     the list of the Extreme preset, cmake/extreme/openshc-sources.txt, in the order of
                           Stronghold_Crusader_Extreme.exe (docs/wiki/extreme.md)
             --version V   the list of a language version, cmake/versions/V/openshc-sources.txt, where V is
                           crusader-<language> or extreme-<language> (docs/wiki/versions.md)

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

Stronghold Crusader Extreme has a list of its own, ordered by the addresses in Extreme: reccmp/functions-extreme.csv
gives them for the original's markers (its original column), and what the CSV cannot name keeps a
STRONGHOLDCRUSADEREXTREME marker. A file whose markers are all Extreme ones has code only Extreme has, and is left out
of the original's list.

The language versions of both games (docs/wiki/versions.md) take the list of their game, with the files of the code
only they have (markers of their module only, as STRONGHOLDCRUSADER_CHINESE or STRONGHOLDCRUSADEREXTREME_CHINESE)
after the file whose marker of the version's module comes last before theirs. Such files are left out of the other
lists.

The output depends only on the source tree, so running the script twice gives a byte-identical file.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE_DIR = 'src/OpenSHC'
MARKER = re.compile(r'^\s*// [A-Z]+: STRONGHOLDCRUSADER 0x([0-9A-Fa-f]+)( FOLDED)?', re.M)
EXTREME_MARKER = re.compile(r'^\s*// [A-Z]+: STRONGHOLDCRUSADEREXTREME 0x([0-9A-Fa-f]+)( FOLDED)?', re.M)
VERSION_MARKER = re.compile(r'^\s*// [A-Z]+: STRONGHOLDCRUSADER(?:EXTREME)?_[A-Z]+ 0x', re.M)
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
# The same places in Extreme
EXTREME_LINK_PLACE = {
    'src/OpenSHC/OS/OS.cpp': (0x00424DB0, -3),
    'src/OpenSHC/OS/UnusedImports.cpp': (0x00424DB0, -2),
    'src/OpenSHC/OS/OSAfterWrite.cpp': (0x00424DB0, -1),
    'src/OpenSHC/UI/Drawing/UnusedUser32Call.cpp': (0x00467D70, 1),
}
# Extreme's linker keeps the copy of Global::DoNothing that the code of the entities emits (0x00402AE0), so that is the
# Extreme marker of DoNothing and of every empty function folded into it. Their files still go where the original has
# them, in the unit in front of TextManager::setTextClipRange (0x0046A140), where Extreme drops its copy.
EXTREME_FOLDED_PLACE = {0x00402AE0: (0x0046A140, -1)}
EXTREME_CSV = 'reccmp/functions-extreme.csv'
_extreme_addresses = {}


def extreme_addresses():
    """{address in the original: address in Extreme} from EXTREME_CSV."""
    if not _extreme_addresses:
        lines = [l for l in read(EXTREME_CSV).splitlines() if l.strip() and not l.startswith('#')]
        columns = lines[0].split('|')
        for line in lines[1:]:
            row = dict(zip(columns, line.split('|')))
            _extreme_addresses[int(row['original'], 16)] = int(row['address'], 16)
    return _extreme_addresses


def read(source):
    with open(os.path.join(ROOT, source), encoding='utf-8') as f:
        return f.read()


def version_marker(version):
    """The marker of a language version's module: crusader-chinese is STRONGHOLDCRUSADER_CHINESE."""
    game, language = version.split('-')
    module = 'STRONGHOLDCRUSADER%s_%s' % ('EXTREME' if game == 'extreme' else '', language.upper())
    return re.compile(r'^\s*// [A-Z]+: %s 0x([0-9A-Fa-f]+)( FOLDED)?' % module, re.M)


def version_only(source):
    """A file with code only language versions have: markers of their modules only."""
    text = read(source)
    return bool(VERSION_MARKER.search(text)) and not MARKER.search(text) and not EXTREME_MARKER.search(text)


def find_sources(extreme=False):
    sources = []
    for directory, _, files in os.walk(os.path.join(ROOT, SOURCE_DIR)):
        for name in files:
            if name.endswith('.cpp'):
                sources.append(os.path.relpath(os.path.join(directory, name), ROOT).replace(os.sep, '/'))
    sources = [source for source in sources if source not in LIBRARY_SOURCES and not version_only(source)]
    if not extreme:
        sources = [source for source in sources
                   if MARKER.search(read(source)) or not EXTREME_MARKER.search(read(source))]
    return sorted(sources)


def address_key(source, extreme=False):
    """The lowest marker address of the file (its LINK_PLACE if it has one), after every address when it has none;
    ties in path order."""
    places = EXTREME_LINK_PLACE if extreme else LINK_PLACE
    if source in places:
        return places[source] + (source,)
    markers = MARKER.findall(read(source))
    if extreme:
        mapped = extreme_addresses()
        markers = [('%x' % mapped[int(a, 16)], folded) for a, folded in markers if int(a, 16) in mapped]
        markers += EXTREME_MARKER.findall(read(source))
    addresses = [int(a, 16) for a, folded in markers if not folded] or [int(a, 16) for a, folded in markers]
    if extreme and addresses and min(addresses) in EXTREME_FOLDED_PLACE:
        return EXTREME_FOLDED_PLACE[min(addresses)] + (source,)
    return (min(addresses) if addresses else 1 << 32, 0, source)


def all_sources():
    sources = []
    for directory, _, files in os.walk(os.path.join(ROOT, SOURCE_DIR)):
        for name in files:
            if name.endswith('.cpp'):
                sources.append(os.path.relpath(os.path.join(directory, name), ROOT).replace(os.sep, '/'))
    return sorted(sources)


def increasing(marked):
    """The longest run of (address, source) pairs, in their order, whose addresses increase."""
    best = []  # best[i]: the run ending at marked[i]
    for i, (address, source) in enumerate(marked):
        run = []
        for j in range(i):
            if marked[j][0] < address and len(best[j]) > len(run):
                run = best[j]
        best.append(run + [marked[i]])
    return max(best, key=len) if best else []


def version_sources(version):
    """The list of the game's sources, with the version's own files after the file whose marker of the version comes
    last before theirs. A file of the game with a marker of the version is such an anchor where the version keeps the
    game's order: the longest run of them whose version addresses increase in the game's order. The others moved in
    the version, and are placed like its own files."""
    extreme = version.startswith('extreme-')
    marker = version_marker(version)
    sources = sorted(find_sources(extreme), key=lambda source: address_key(source, extreme))
    own = []
    for source in [source for source in all_sources() if version_only(source)]:
        addresses = [int(a, 16) for a, folded in marker.findall(read(source))]
        if addresses:
            own.append((min(addresses), source))
    marked = []
    for source in sources:
        addresses = [int(a, 16) for a, folded in marker.findall(read(source)) if not folded]
        if addresses:
            marked.append((min(addresses), source))
    anchors = increasing(marked)
    moved = set(source for address, source in marked) - set(source for address, source in anchors)
    own.extend(entry for entry in marked if entry[1] in moved)
    sources = [source for source in sources if source not in moved]
    after = {}
    for address, source in sorted(own):
        before = [anchor for anchor in anchors if anchor[0] < address]
        after.setdefault(before[-1][1] if before else None, []).append(source)
    result = list(after.get(None, []))
    for source in sources:
        result.append(source)
        result.extend(after.get(source, []))
    return result


def main(argv):
    out = None
    check = False
    extreme = False
    version = None
    args = list(argv)
    while args:
        arg = args.pop(0)
        if arg == '--check':
            check = True
        elif arg == '--out' and args:
            out = args.pop(0)
        elif arg == '--extreme':
            extreme = True
        elif arg == '--version' and args:
            version = args.pop(0)
        else:
            print(__doc__)
            return 2

    if version:
        if out is None:
            out = os.path.join(ROOT, 'cmake', 'versions', version, 'openshc-sources.txt')
        sources = version_sources(version)
    else:
        if out is None:
            out = os.path.join(ROOT, 'cmake', *(['extreme'] if extreme else []) + ['openshc-sources.txt'])
        sources = sorted(find_sources(extreme), key=lambda source: address_key(source, extreme))
    text = ''.join(source + '\n' for source in sources)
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
    print('%s is out of date; run python cmake/generate-openshc-sources.py%s'
          % (name, ' --version ' + version if version else ' --extreme' if extreme else ''))
    return 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
