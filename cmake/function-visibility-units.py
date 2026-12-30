"""Generate the translation units that cmake/function-visibility.txt asks for.

    python cmake/function-visibility-units.py ROOT MANIFEST SOURCES_LIST OUT_DIR [DATA_MANIFEST [ORDER_MANIFEST
                                              [PADDING_MANIFEST]]]

Called by CMakeLists.txt when OPENSHC_FUNCTION_VISIBILITY_UNITS is ON. The manifest lists, per caller, the callees
whose bodies the caller must see when it is compiled. A function can be defined only once, so every caller and callee
joined by an entry ends up in one group, and each group becomes one wrapper file that #includes its members' .cpp
files. The build then compiles the wrappers instead of the members, and the members leave the /GL list.

ROOT          the source tree (CMAKE_SOURCE_DIR)
MANIFEST      cmake/function-visibility.txt
SOURCES_LIST  a file with the build's OpenSHC sources, one per line, as CMake has them
OUT_DIR       where the wrappers and units.cmake are written (in the build tree)
DATA_MANIFEST cmake/data-visibility.txt (optional)
ORDER_MANIFEST cmake/unit-order.txt (optional)
PADDING_MANIFEST cmake/unit-padding.txt (optional)

Manifest syntax, one name per line (fully qualified, as the definition in the .cpp spells it):

    # a comment (also indented); blank lines are ignored
    inline OpenSHC::Rendering::ViewportRenderState::xyAreValid          header function (declaration only)
    OpenSHC::Map::Units::UnitsState::UpdateHunter                       caller: starts an entry
        OpenSHC::Map::Units::UnitsState::findHuntingTarget              unit-mate: joins the caller's group
        inline OpenSHC::Synchrony::GameSynchronyState::isAIPlayer        sees a header function

- An unindented name starts an entry; the indented names below it are the callees whose bodies it must see.
  A plain callee joins the caller's group (one wrapper for both).
- `inline NAME` marks NAME as a header function: a function the original defined in a header, so every unit that
  used it saw its body without becoming one unit with it. Unindented it only declares that; indented under a caller
  it declares it and says that the caller sees it. Once NAME is a header function anywhere in the manifest, a plain
  indented mention of it means "sees" as well, never "joins".
- A header function never joins two groups. Its .cpp is #included at the top of every wrapper that has a member
  listed as seeing it, so listing it under any member of a unit gives the whole unit its body. In the unit of the
  original that also held its address, it is #included at that place among the members instead. A caller that is in
  no group gets a wrapper of its own with the include. The header function's .cpp also stays in the normal source
  list, so it is still built when no wrapper includes it.
- That is only legal C++ when the definition is `inline`: the definition line after the FUNCTION marker must say
  `HEADER_INLINE` (src/precomp/CompileMacros.h), otherwise the generator stops with an error. The macro is `inline`
  when the units are built; without them (Debug builds) the .cpp is the only definition and must emit the function.
  A header function cannot be a caller with unit-mates.

A manifest without `inline` lines and comments means what it meant before header functions existed, and gives the
same wrappers and units.cmake.

LAYOUT_MANIFEST (the 8th argument, a layout's unit-groups.txt) has the same syntax and adds its entries to MANIFEST's.
There an indented `- NAME` takes the pair (caller, NAME) out of MANIFEST's entries instead: for a function that the
original's layout defined in a translation unit of its own, away from its callers. A name may also be the path of a
.cpp, spelled as in SOURCES_LIST: it stands for that file's functions. Overloads share their qualified name, and the
functions only a language version has carry no marker of the English module, which the names are read from.

units.cmake sets OPENSHC_VISIBILITY_UNIT_FILES (the wrappers), OPENSHC_VISIBILITY_MEMBER_FILES (the sources they
replace, spelled as in SOURCES_LIST) and OPENSHC_VISIBILITY_SOURCES_IN_ORDER (SOURCES_LIST with each wrapper in the
place of its median member, so the link order stays that of the list where most of each unit's members are). Only sources in the build are grouped; an
entry whose caller or callee is not in the build simply has no effect.

A wrapper includes its members in the order of SOURCES_LIST, which is the original's address order, except that the
definitions of globals (cmake/data-visibility.txt) come first. Both choices change the code of some members: a
global defined after the function that uses it lost 6 points on two slider render functions.

Two things would break a wrapper:
- a .cpp included twice: groups are formed over files, not functions, so a file that defines several listed
  functions lands in exactly one group;
- two members defining the same internal-linkage name (a file-scope `static`, or anything in an anonymous
  namespace): such a group is not wrapped, its files build as before, and the clash is printed. The check reads the
  source line by line rather than parsing it, so a `{` or `}` inside a string literal or a comment can hide a
  static from it. A clash it misses is not silent: the wrapper then fails to compile (C2084, function already has a
  body). The header functions a wrapper includes take part in the check.

Names in the manifest that no .cpp in the build defines are skipped, and their count and names are printed.

DATA_MANIFEST lists, per global, the functions that must see the global's definition when they are compiled. MSVC
reads a 16-bit global it sees only `extern` with `mov ax, word ptr [g]` and extends the value later, and a global
whose definition is in the translation unit with one `movzx eax, word ptr [g]`; some functions of the original show
the second form:

    # a comment; blank lines are ignored
    OpenSHC::COL_MAGENTA                                        global: starts an entry
        OpenSHC::IO::BitMapState::blitBitmap24BitToSurface565   a function that sees its definition

The .cpp that defines the global joins the group of each listed function, like a unit-mate, so the definition stays
plain C++ and is compiled once. Every global, function and group of one entry therefore becomes one unit, and the
whole .cpp joins it: a global listed here should have a .cpp of its own (src/OpenSHC/Globals/NAME.cpp), not share
Globals.cpp with the others. Globals and functions that are not in the build are skipped and printed, as above.

ORDER_MANIFEST gives units of the original whose functions the compiler only emits in the original's order when it
reads the members in one particular order (the manifest says why). Each entry is a `unit` line followed by the
unit's .cpp files, indented, in the order the wrapper includes them:

    # a comment; blank lines are ignored
    unit without-pch                                            starts an entry; `without-pch` is optional
        src/OpenSHC/Audio/mss/SoundSystem/stopMusicPlayback.cpp a member, spelled as in cmake/openshc-sources.txt

The listed files join one group, like unit-mates. The wrapper includes them in the listed order, before any other
member of the group (those keep the usual order and are printed), and the unit is linked in the place of the member
that comes first in SOURCES_LIST rather than its median one: it is the whole unit of the original. `without-pch` builds the wrapper without the precompiled header: the
wrapper includes src/precomp/pch.h itself, and units.cmake lists it in OPENSHC_VISIBILITY_UNITS_WITHOUT_PCH. Files
that are not in the build are skipped and printed.

PADDING_MANIFEST gives members a number of extra symbols in front of them, for functions whose register choices depend
on the translation unit's symbol count (docs/wiki/matching-tricks.md, 14):

    # a comment; blank lines are ignored
    src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp 12          a .cpp, spelled as in cmake/openshc-sources.txt, and N

The wrapper declares N dummy typedefs (pad_lines) right before it includes that .cpp, so only that member and the
ones after it in the wrapper get other symbol numbers. A .cpp in no group gets a wrapper of its own, which holds the
padding and the .cpp. N may be 0: the file then gets its wrapper without padding, which is what
tools/compiler-internals/real_shift_sweep.py --before sweeps from. The .cpp of a header function cannot be padded.
Files that are not in the build are skipped and printed.
"""
import io
import os
import re
import sys

MARK = re.compile(r'// FUNCTION: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)[^\n]*\n')
# a function that only Crusader Extreme has carries only its marker
MARK_EXTREME = re.compile(r'// FUNCTION: STRONGHOLDCRUSADEREXTREME (0x[0-9A-Fa-f]+)[^\n]*\n')
NAMESPACE = re.compile(r'namespace\s+(\w+)\s*\{|(\{)|\}')
DEFINITION = re.compile(r'([\w:]+)\s*\(')
INLINE = 'inline '


def read(path):
    return io.open(path, encoding='utf-8', errors='replace').read()


def marked_functions(text):
    """[(address, fully qualified name, text between the marker and the name)] for the functions marked in TEXT,
    the names as the definitions spell them."""
    out = []
    for m in list(MARK.finditer(text)) or list(MARK_EXTREME.finditer(text)):
        stack = []  # namespace name, or None for any other brace
        for t in NAMESPACE.finditer(text, 0, m.start()):
            if t.group(1) or t.group(2):
                stack.append(t.group(1))
            elif stack:
                stack.pop()
        d = DEFINITION.search(text, m.end())
        if d:
            out.append((int(m.group(1), 16), '::'.join([n for n in stack if n] + [d.group(1)]),
                        text[m.end():d.start()]))
    return out


def defined_names(text):
    """Fully qualified names of the functions marked in TEXT, as the definitions spell them."""
    return [name for _, name, _ in marked_functions(text)]


def is_inline_definition(text, name):
    """True when the definition of NAME in TEXT (the line after its FUNCTION marker) is declared `HEADER_INLINE` (or
    `inline`)."""
    for _, n, prefix in marked_functions(text):
        if n == name:
            return re.search(r'\b(HEADER_INLINE|inline)\b', prefix) is not None
    return False


def namespace_path(text, end):
    """The namespaces open at END in TEXT, or None when END is inside any other brace."""
    stack = []  # namespace name, or None for any other brace
    for t in NAMESPACE.finditer(text, 0, end):
        if t.group(1) or t.group(2):
            stack.append(t.group(1))
        elif stack:
            stack.pop()
    return None if None in stack else stack


def defines_global(text, name):
    """True when TEXT defines the global NAME (fully qualified) at namespace scope, not only declares it."""
    short = name.rsplit('::', 1)[-1]
    for m in re.finditer(r'^[ \t]*(?!extern\b|typedef\b|using\b|return\b|//|#)[^;(){}\n]*\b%s[ \t]*(?:=|;|\[)'
                         % re.escape(short), text, re.M):
        path = namespace_path(text, m.start())
        if path is not None and '::'.join(path + [short]) == name:
            return True
    return False


def parse_data_manifest(manifest):
    """[(global, [function])] in file order."""
    entries = []
    for number, line in enumerate(io.open(manifest, encoding='utf-8'), 1):
        text = line.strip()
        if not text or text.startswith('#'):
            continue
        if line.startswith((' ', '\t')):
            if not entries:
                sys.exit('%s:%d: an indented function before any global; each entry starts with an unindented global'
                         % (manifest, number))
            entries[-1][1].append(text)
        else:
            entries.append((text, []))
    return entries


def internal_names(text):
    """Names with internal linkage defined at file scope: `static` definitions directly inside namespaces, and
    whatever an anonymous namespace defines at its own top level. Comments and strings are not stripped: a false
    hit only makes a group fall back to separate files, and a brace inside one can hide a name (see the module
    docstring)."""
    names = set()
    stack = []  # one entry per open brace: 'ns', 'anon' or 'block'
    decl = re.compile(r'^(?:static\s+)?(?:[\w:<>,*&]+\s+)+[*&]*(\w+)\s*(?:\(|=|\[|;)')
    for raw in text.splitlines():
        line = raw.strip()
        if line.startswith(('//', '#')):
            continue
        at_ns_scope = all(k in ('ns', 'anon') for k in stack)
        if at_ns_scope:
            m = decl.match(line)
            if m and (line.startswith('static') or (stack and stack[-1] == 'anon')):
                names.add(m.group(1))
        for tok in re.finditer(r'namespace\s+\w+\s*\{|namespace\s*\{|\{|\}', line):
            t = tok.group(0)
            if t == '}':
                if stack:
                    stack.pop()
            elif t.startswith('namespace'):
                stack.append('anon' if re.match(r'namespace\s*\{', t) else 'ns')
            else:
                stack.append('block')
    return names


def parse_order_manifest(manifest):
    """[(set of options, [file])] in file order."""
    entries = []
    for number, line in enumerate(io.open(manifest, encoding='utf-8'), 1):
        text = line.strip()
        if not text or text.startswith('#'):
            continue
        if line.startswith((' ', '\t')):
            if not entries:
                sys.exit('%s:%d: an indented file before any `unit` line' % (manifest, number))
            entries[-1][1].append(text)
            continue
        words = text.split()
        if words[0] != 'unit' or any(w != 'without-pch' for w in words[1:]):
            sys.exit('%s:%d: expected `unit` or `unit without-pch`' % (manifest, number))
        entries.append((set(words[1:]), []))
    return entries


def parse_padding_manifest(manifest):
    """[(file, N)] in file order."""
    entries = []
    for number, line in enumerate(io.open(manifest, encoding='utf-8'), 1):
        text = line.split('#', 1)[0].strip()
        if not text:
            continue
        words = text.split()
        if len(words) != 2 or not words[1].isdigit():
            sys.exit('%s:%d: expected `FILE N`' % (manifest, number))
        entries.append((words[0], int(words[1])))
    return entries


def pad_lines(path, n, first=0):
    """The dummy declarations that pad PATH's place in its wrapper, numbered from FIRST (real_shift_sweep.py --before
    adds more after the manifest's N). The names carry the file name, so two padded members of a wrapper do not
    clash."""
    tag = re.sub(r'\W', '_', os.path.splitext(os.path.basename(path))[0])
    return ''.join('typedef short __unitpad_%s_%d;\n' % (tag, k) for k in range(first, first + n))


def parse_manifest(manifest):
    """(entries, headers): entries is [(caller, [(callee, marked inline)])] in file order, headers the set of names
    marked `inline` anywhere."""
    entries, headers, cur = [], set(), None
    for number, line in enumerate(io.open(manifest, encoding='utf-8'), 1):
        text = line.strip()
        if not text or text.startswith('#'):
            continue
        if line.startswith((' ', '\t')) and text.startswith('-'):
            if not cur:
                sys.exit('%s:%d: a `- NAME` line belongs under a caller' % (manifest, number))
            cur[1].append((text[1:].strip(), None))  # None: the pair is dropped (LAYOUT_MANIFEST)
            continue
        inline = text.startswith(INLINE)
        name = text[len(INLINE):].strip() if inline else text
        if inline:
            headers.add(name)
        if line.startswith((' ', '\t')):
            if cur is None:
                sys.exit('%s:%d: an indented callee before any caller; each entry starts with an unindented caller'
                         % (manifest, number))
            if cur is False:
                sys.exit('%s:%d: an indented line under an unindented `inline` declaration; callees belong under a '
                         'caller' % (manifest, number))
            cur[1].append((name, inline))
        elif inline:
            cur = False  # a declaration takes no indented lines
        else:
            cur = (name, [])
            entries.append(cur)
    return entries, headers


def main(argv):
    root, manifest, sources_list, out_dir = argv[:4]
    data_manifest = argv[4] if len(argv) > 4 else None
    order_manifest = argv[5] if len(argv) > 5 else None
    padding_manifest = argv[6] if len(argv) > 6 else None
    layout_manifest = argv[7] if len(argv) > 7 else None  # groups of one layout only (cmake/extreme)
    root = os.path.abspath(root)
    sources = [l.strip() for l in io.open(sources_list, encoding='utf-8') if l.strip()]

    def key(path):
        return os.path.normcase(os.path.abspath(os.path.join(root, path)))
    in_build = dict((key(s), s) for s in sources)

    where = {}  # qualified name -> source entry
    for d, _, files in os.walk(os.path.join(root, 'src', 'OpenSHC')):
        for f in files:
            if f.endswith('.cpp'):
                p = os.path.join(d, f)
                if os.path.normcase(os.path.abspath(p)) in in_build:
                    for n in defined_names(read(p)):
                        where.setdefault(n, in_build[os.path.normcase(os.path.abspath(p))])

    entries, headers = parse_manifest(manifest)
    if any(m is None for _, callees in entries for _, m in callees):
        sys.exit('function-visibility: `- NAME` lines only belong in a layout\'s unit-groups.txt: %s' % manifest)
    if layout_manifest:
        more, more_headers = parse_manifest(layout_manifest)
        drops = set((c, n) for c, callees in more for n, m in callees if m is None)
        entries = [(c, [(n, m) for n, m in callees if (c, n) not in drops]) for c, callees in entries]
        entries += [(c, [(n, m) for n, m in callees if m is not None]) for c, callees in more]
        headers |= more_headers
    # a .cpp path (as SOURCES_LIST spells it) stands for its file: for overloads, which share their name
    for n in set(n for c, callees in entries for n in [c] + [x for x, _ in callees] if n.endswith('.cpp')):
        if key(n) in in_build:
            where[n] = in_build[key(n)]

    # Header functions must be defined `inline`, and are never grouped.
    not_inline = sorted(h for h in headers if h in where and not is_inline_definition(read(os.path.join(root, where[h])), h))
    if not_inline:
        sys.exit('function-visibility: header functions must be defined `HEADER_INLINE` in their .cpp (the definition '
                 'line after the FUNCTION marker), or a wrapper that includes them would define them twice: %s'
                 % '; '.join('%s (%s)' % (h, where[h]) for h in not_inline))
    bad_callers = sorted(set(c for c, callees in entries if c in headers and any(n not in headers for n, _ in callees)))
    if bad_callers:
        sys.exit('function-visibility: a header function cannot have unit-mates, it is never part of a group: %s'
                 % ', '.join(bad_callers))
    header_files = set(where[h] for h in headers if h in where)

    parent = {}

    def find(x):
        parent.setdefault(x, x)
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    missing = set()
    sees = {}  # member file -> set of header files it sees
    for caller, callees in entries:
        names = [caller] + [n for n, _ in callees]
        missing.update(n for n in names if n not in where)
        if caller not in where:
            continue
        for c, _ in callees:
            if c not in where or where[c] == where[caller]:
                continue
            if c in headers:
                find(where[caller])  # the caller gets a wrapper, alone if no entry joins it to others
                sees.setdefault(where[caller], set()).add(where[c])
            else:
                parent[find(where[caller])] = find(where[c])
    data_entries = parse_data_manifest(data_manifest) if data_manifest else []
    data_files = set()
    for name, functions in data_entries:
        short = name.rsplit('::', 1)[-1]
        defining = [s for s in sources if s.endswith('.cpp') and short in read(os.path.join(root, s))
                    and defines_global(read(os.path.join(root, s)), name)]
        if not defining:
            missing.add(name)
            continue
        data = defining[0]
        if data in header_files:
            sys.exit('function-visibility: %s is defined in %s, the .cpp of a header function, which never joins a '
                     'group' % (name, data))
        data_files.add(data)
        find(data)
        for f in functions:
            if f not in where:
                missing.add(f)
                continue
            parent[find(where[f])] = find(data)
    order_entries = parse_order_manifest(order_manifest) if order_manifest else []
    listed_order, without_pch = {}, set()  # member -> (entry, position); the members of `without-pch` entries
    for e, (options, files) in enumerate(order_entries):
        missing.update(f for f in files if key(f) not in in_build)
        files = [in_build[key(f)] for f in files if key(f) in in_build]
        for i, f in enumerate(files):
            if f in listed_order:
                sys.exit('function-visibility: %s is listed twice in %s' % (f, order_manifest))
            listed_order[f] = (e, i)
            parent[find(f)] = find(files[0])
            if 'without-pch' in options:
                without_pch.add(f)
    padding = {}  # member -> number of dummy symbols before it
    for f, n in (parse_padding_manifest(padding_manifest) if padding_manifest else []):
        if key(f) not in in_build:
            missing.add(f)
            continue
        f = in_build[key(f)]
        if f in padding:
            sys.exit('function-visibility: %s is listed twice in %s' % (f, padding_manifest))
        if f in header_files:
            sys.exit('function-visibility: %s is the .cpp of a header function, which cannot be padded' % f)
        padding[f] = n
        find(f)  # a file in no group gets a wrapper of its own
    if missing:
        print('function-visibility: %d names have no .cpp in this build and are skipped: %s'
              % (len(missing), ', '.join(sorted(missing))))
    grouped_headers = sorted(f for f in header_files if f in parent)
    if grouped_headers:
        sys.exit('function-visibility: the .cpp of a header function is also a member of a group (another function '
                 'of that file is listed as a caller or unit-mate): %s' % ', '.join(grouped_headers))
    groups = {}
    for f in list(parent):
        groups.setdefault(find(f), []).append(f)

    if not os.path.isdir(out_dir):
        os.makedirs(out_dir)
    units, members, unit_groups, units_without_pch = [], [], [], []
    order = dict((s, i) for i, s in enumerate(sources))
    with_headers = with_data = 0
    for g in sorted((sorted(g, key=lambda f: (f not in listed_order, listed_order.get(f), f not in data_files,
                                              order[f])) for g in groups.values()),
                    key=lambda g: min(order[f] for f in g)):
        included = sorted(set(h for f in g for h in sees.get(f, ())), key=order.get)
        seen, clash = {}, []
        for f in included + g:
            for n in internal_names(read(os.path.join(root, f))):
                if n in seen:
                    clash.append('%s (%s and %s)' % (n, seen[n], f))
                seen.setdefault(n, f)
        if clash:
            print('function-visibility: not grouping %d files, internal names clash: %s' % (len(g), '; '.join(clash)))
            continue
        path = os.path.join(out_dir, 'unit_%03d.cpp' % len(units)).replace(os.sep, '/')
        text = '// Generated from cmake/function-visibility.txt by cmake/function-visibility-units.py. Do not edit.\n'
        if g[0] in listed_order:
            unlisted = [f for f in g if f not in listed_order]
            if unlisted:
                print('function-visibility: %s: %d members are not in %s, included after the listed ones: %s'
                      % (os.path.basename(path), len(unlisted), os.path.basename(order_manifest), ', '.join(unlisted)))
        if g[0] in without_pch:
            text += '#include "%s"\n' % os.path.join(root, 'src', 'precomp', 'pch.h').replace(os.sep, '/')
            units_without_pch.append(path)
        # A header function whose address lies inside the unit is included at its place among the members.
        lines = list(g)
        if g[0] not in listed_order:
            for h in reversed(included):
                if any(order[f] < order[h] for f in g if f not in data_files):
                    lines.insert(next((i for i, f in enumerate(lines) if f not in data_files and order[f] > order[h]),
                                      len(lines)), h)
            included = [h for h in included if h not in lines]
        if included:
            text += '// Header functions (defined inline), seen by members of this unit:\n'
            text += ''.join('#include "%s"\n' % os.path.join(root, f).replace(os.sep, '/') for f in included)
            text += '// Members:\n'
            with_headers += 1
        for f in lines:
            if f in padding:
                text += '// cmake/unit-padding.txt: %d symbols\n' % padding[f] + pad_lines(f, padding[f])
            text += '#include "%s"\n' % os.path.join(root, f).replace(os.sep, '/')
        if not os.path.exists(path) or read(path) != text:  # unchanged wrappers keep their timestamps
            io.open(path, 'w', encoding='utf-8', newline='\n').write(text)
        units.append(path)
        unit_groups.append(g)
        with_data += any(f in data_files for f in g)
        members.extend(g)
    with io.open(os.path.join(out_dir, 'units.cmake'), 'w', encoding='utf-8', newline='\n') as o:
        o.write('set(OPENSHC_VISIBILITY_UNIT_FILES\n%s)\n' % ''.join('    "%s"\n' % u for u in units))
        o.write('set(OPENSHC_VISIBILITY_MEMBER_FILES\n%s)\n' % ''.join('    "%s"\n' % m for m in members))
        o.write('set(OPENSHC_VISIBILITY_UNITS_WITHOUT_PCH\n%s)\n' % ''.join('    "%s"\n' % u for u in units_without_pch))
        unit_of = {}
        for u, g in zip(units, unit_groups):
            for f in g:
                unit_of[f] = u
        # A unit is linked in the place of its median member, so one member the original defines elsewhere (a callee
        # whose body a caller must see) does not move the whole unit to that member's address.
        anchor = {}
        # A unit of cmake/unit-order.txt lists the whole unit of the original, so it goes where its first member is.
        for u, g in zip(units, unit_groups):
            by_order = sorted(g, key=order.get)
            anchor[by_order[0] if g[0] in listed_order else by_order[(len(g) - 1) // 2]] = u
        in_order = []
        for s in sources:
            u = unit_of.get(s)
            if u is None:
                in_order.append(s)
            elif s in anchor:
                in_order.append(anchor[s])
        o.write('set(OPENSHC_VISIBILITY_SOURCES_IN_ORDER\n%s)\n' % ''.join('    "%s"\n' % s for s in in_order))
    print('function-visibility: %d units holding %d source files' % (len(units), len(members)))
    if headers:
        print('function-visibility: %d header functions (%d in this build), included by %d units'
              % (len(headers), len(header_files), with_headers))
    if padding:
        print('function-visibility: %d padded members, %d symbols' % (len(padding), sum(padding.values())))
    if data_entries:
        print('function-visibility: %d globals (%d .cpp files in this build), defined in %d units'
              % (len(data_entries), len(data_files), with_data))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
