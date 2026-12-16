"""Generate the translation units that cmake/function-visibility.txt asks for.

    python cmake/function-visibility-units.py ROOT MANIFEST SOURCES_LIST OUT_DIR [DATA_MANIFEST]

Called by CMakeLists.txt when OPENSHC_FUNCTION_VISIBILITY_UNITS is ON. The manifest lists, per caller, the callees
whose bodies the caller must see when it is compiled. A function can be defined only once, so every caller and callee
joined by an entry ends up in one group, and each group becomes one wrapper file that #includes its members' .cpp
files. The build then compiles the wrappers instead of the members, and the members leave the /GL list.

ROOT          the source tree (CMAKE_SOURCE_DIR)
MANIFEST      cmake/function-visibility.txt
SOURCES_LIST  a file with the build's OpenSHC sources, one per line, as CMake has them
OUT_DIR       where the wrappers and units.cmake are written (in the build tree)
DATA_MANIFEST cmake/data-visibility.txt (optional)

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
  listed as seeing it, so listing it under any member of a unit gives the whole unit its body. A caller that is in
  no group gets a wrapper of its own with the include. The header function's .cpp also stays in the normal source
  list, so it is still built when no wrapper includes it.
- That is only legal C++ when the definition is `inline`: the definition line after the FUNCTION marker must say
  `inline`, otherwise the generator stops with an error. A header function cannot be a caller with unit-mates.

A manifest without `inline` lines and comments means what it meant before header functions existed, and gives the
same wrappers and units.cmake.

units.cmake sets OPENSHC_VISIBILITY_UNIT_FILES (the wrappers) and OPENSHC_VISIBILITY_MEMBER_FILES (the sources they
replace, spelled as in SOURCES_LIST). Only sources in the build are grouped; an entry whose caller or callee is not
in the build simply has no effect.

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

A global works like a header function: its .cpp is #included at the top of the wrapper of every listed function (a
function in no group gets a wrapper of its own), and stays in the normal source list. A definition can be in several
translation units only when it is `__declspec(selectany)`, so the global must be defined that way, in a .cpp of its
own, or the generator stops with an error. Globals and functions that are not in the build are skipped and printed,
as above.
"""
import io
import os
import re
import sys

MARK = re.compile(r'// FUNCTION: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)[^\n]*\n')
NAMESPACE = re.compile(r'namespace\s+(\w+)\s*\{|(\{)|\}')
DEFINITION = re.compile(r'([\w:]+)\s*\(')
INLINE = 'inline '
SELECTANY = re.compile(r'__declspec\(selectany\)[^;=(]*?\b(\w+)\s*(?:=|;|\[)')


def read(path):
    return io.open(path, encoding='utf-8', errors='replace').read()


def marked_functions(text):
    """[(address, fully qualified name, text between the marker and the name)] for the functions marked in TEXT,
    the names as the definitions spell them."""
    out = []
    for m in MARK.finditer(text):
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
    """True when the definition of NAME in TEXT (the line after its FUNCTION marker) is declared `inline`."""
    for _, n, prefix in marked_functions(text):
        if n == name:
            return re.search(r'\binline\b', prefix) is not None
    return False


def selectany_names(text):
    """Fully qualified names of the globals TEXT defines `__declspec(selectany)`."""
    out = []
    for m in SELECTANY.finditer(text):
        stack = []  # namespace name, or None for any other brace
        for t in NAMESPACE.finditer(text, 0, m.start()):
            if t.group(1) or t.group(2):
                stack.append(t.group(1))
            elif stack:
                stack.pop()
        out.append('::'.join([n for n in stack if n] + [m.group(1)]))
    return out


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


def parse_manifest(manifest):
    """(entries, headers): entries is [(caller, [(callee, marked inline)])] in file order, headers the set of names
    marked `inline` anywhere."""
    entries, headers, cur = [], set(), None
    for number, line in enumerate(io.open(manifest, encoding='utf-8'), 1):
        text = line.strip()
        if not text or text.startswith('#'):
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
    root = os.path.abspath(root)
    sources = [l.strip() for l in io.open(sources_list, encoding='utf-8') if l.strip()]

    def key(path):
        return os.path.normcase(os.path.abspath(os.path.join(root, path)))
    in_build = dict((key(s), s) for s in sources)

    where = {}  # qualified name -> source entry
    data_where = {}  # qualified name of a selectany global -> source entry
    for d, _, files in os.walk(os.path.join(root, 'src', 'OpenSHC')):
        for f in files:
            if f.endswith('.cpp'):
                p = os.path.join(d, f)
                if os.path.normcase(os.path.abspath(p)) in in_build:
                    text = read(p)
                    for n in defined_names(text):
                        where.setdefault(n, in_build[os.path.normcase(os.path.abspath(p))])
                    for n in selectany_names(text):
                        data_where.setdefault(n, in_build[os.path.normcase(os.path.abspath(p))])

    entries, headers = parse_manifest(manifest)

    # Header functions must be defined `inline`, and are never grouped.
    not_inline = sorted(h for h in headers if h in where and not is_inline_definition(read(os.path.join(root, where[h])), h))
    if not_inline:
        sys.exit('function-visibility: header functions must be defined `inline` in their .cpp (the definition line '
                 'after the FUNCTION marker), or a wrapper that includes them would define them twice: %s'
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
        if name not in data_where:
            # a plain definition somewhere in the build is a mistake, not a global left out of a narrowed build
            short = name.rsplit('::', 1)[-1]
            plain = [s for s in sources if re.search(r'^(?![ \t]*extern\b)[^/#\n]*\b%s[ \t]*(?:=|;|\[)' % short,
                                                     read(os.path.join(root, s)), re.M)]
            if plain:
                sys.exit('function-visibility: %s is listed in %s but not defined `__declspec(selectany)` in a .cpp of '
                         'its own, so a wrapper that includes its definition would define it twice: %s'
                         % (name, data_manifest, ', '.join(plain)))
            missing.add(name)
            continue
        data_files.add(data_where[name])
        for f in functions:
            if f not in where:
                missing.add(f)
                continue
            find(where[f])  # the function gets a wrapper, alone if no entry joins it to others
            sees.setdefault(where[f], set()).add(data_where[name])
    if missing:
        print('function-visibility: %d names have no .cpp in this build and are skipped: %s'
              % (len(missing), ', '.join(sorted(missing))))
    grouped_headers = sorted(f for f in header_files | data_files if f in parent)
    if grouped_headers:
        sys.exit('function-visibility: the .cpp of a header function is also a member of a group (another function '
                 'of that file is listed as a caller or unit-mate): %s' % ', '.join(grouped_headers))
    groups = {}
    for f in list(parent):
        groups.setdefault(find(f), []).append(f)

    if not os.path.isdir(out_dir):
        os.makedirs(out_dir)
    units, members = [], []
    order = dict((s, i) for i, s in enumerate(sources))
    with_headers = with_data = 0
    for g in sorted((sorted(g, key=order.get) for g in groups.values()), key=lambda g: order[g[0]]):
        included = sorted(set(h for f in g for h in sees.get(f, ())), key=order.get)
        functions = [h for h in included if h not in data_files]
        data = [h for h in included if h in data_files]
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
        if functions:
            text += '// Header functions (defined inline), seen by members of this unit:\n'
            text += ''.join('#include "%s"\n' % os.path.join(root, f).replace(os.sep, '/') for f in functions)
            with_headers += 1
        if data:
            text += '// Data (defined selectany) from cmake/data-visibility.txt, seen by members of this unit:\n'
            text += ''.join('#include "%s"\n' % os.path.join(root, f).replace(os.sep, '/') for f in data)
            with_data += 1
        if included:
            text += '// Members:\n'
        text += ''.join('#include "%s"\n' % os.path.join(root, f).replace(os.sep, '/') for f in g)
        if not os.path.exists(path) or read(path) != text:  # unchanged wrappers keep their timestamps
            io.open(path, 'w', encoding='utf-8', newline='\n').write(text)
        units.append(path)
        members.extend(g)
    with io.open(os.path.join(out_dir, 'units.cmake'), 'w', encoding='utf-8', newline='\n') as o:
        o.write('set(OPENSHC_VISIBILITY_UNIT_FILES\n%s)\n' % ''.join('    "%s"\n' % u for u in units))
        o.write('set(OPENSHC_VISIBILITY_MEMBER_FILES\n%s)\n' % ''.join('    "%s"\n' % m for m in members))
    print('function-visibility: %d units holding %d source files' % (len(units), len(members)))
    if headers:
        print('function-visibility: %d header functions (%d in this build), included by %d units'
              % (len(headers), len(header_files), with_headers))
    if data_entries:
        print('function-visibility: %d data definitions (%d in this build), included by %d units'
              % (len(data_entries), len(data_files), with_data))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
