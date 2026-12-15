"""Remove from cmake/compiler-flags-gl.txt every file that a wrapper unit or a header function covers.

    python cmake/prune-gl-list.py            rewrite cmake/compiler-flags-gl.txt
    python cmake/prune-gl-list.py --check    exit 1 if the committed list still holds such files (nothing written)

Reads
  cmake/function-visibility.txt       the manifest (see cmake/function-visibility-units.py for the syntax)
  cmake/compiler-flags-gl.txt         the files compiled with /GL, one per line
  src/OpenSHC/**/*.cpp                every source of the tree, as the build list

Writes cmake/compiler-flags-gl.txt without
  - every member of a unit that cmake/function-visibility-units.py generates from the manifest when all sources are
    in the build (the generator itself is run, into a scratch directory under tmp/, so clash fallbacks and every
    other rule are the generator's own), and
  - the .cpp of every header function (`inline NAME` in the manifest): its callers see it through their wrapper.
The remaining lines stay as they are, in their order. A wrapper is compiled without /GL and its members cannot be
seen through /GL by other files any more, so a /GL flag on a member only costs link time.

Prints the removed files (and why) and the number kept.
"""
import importlib.util
import io
import os
import re
import shutil
import sys
import tempfile

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
MANIFEST = os.path.join(ROOT, 'cmake', 'function-visibility.txt')
GL_LIST = os.path.join(ROOT, 'cmake', 'compiler-flags-gl.txt')
GENERATOR = os.path.join(ROOT, 'cmake', 'function-visibility-units.py')


def load_generator():
    spec = importlib.util.spec_from_file_location('function_visibility_units', GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def all_sources():
    out = []
    for d, dirs, files in os.walk(os.path.join(ROOT, 'src', 'OpenSHC')):
        dirs.sort()
        out.extend(os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, '/') for f in sorted(files)
                   if f.endswith('.cpp'))
    return out


def unit_members(fvu):
    """The member files of every unit the generator writes for the whole tree."""
    scratch_root = os.path.join(ROOT, 'tmp')
    if not os.path.isdir(scratch_root):
        os.makedirs(scratch_root)
    scratch = tempfile.mkdtemp(prefix='prune-gl-', dir=scratch_root)
    try:
        sources = os.path.join(scratch, 'sources.txt')
        io.open(sources, 'w', encoding='utf-8', newline='\n').write('\n'.join(all_sources()) + '\n')
        out = os.path.join(scratch, 'units')
        stdout = sys.stdout
        sys.stdout = io.StringIO()  # the generator's own summary is not this script's output
        try:
            status = fvu.main([ROOT, MANIFEST, sources, out])
        finally:
            sys.stdout = stdout
        if status:
            sys.exit('prune-gl-list: function-visibility-units.py failed')
        text = io.open(os.path.join(out, 'units.cmake'), encoding='utf-8').read()
    finally:
        shutil.rmtree(scratch)
    block = text.split('set(OPENSHC_VISIBILITY_MEMBER_FILES', 1)[1]
    return set(re.findall(r'"([^"]+)"', block))


def header_files(fvu):
    """The .cpp files of the header functions the manifest declares."""
    _, headers = fvu.parse_manifest(MANIFEST)
    out = set()
    for path in all_sources():
        if any(n in headers for n in fvu.defined_names(fvu.read(os.path.join(ROOT, path)))):
            out.add(path)
    return out


def main(argv):
    check = '--check' in argv
    fvu = load_generator()
    members = unit_members(fvu)
    headers = header_files(fvu)
    lines = io.open(GL_LIST, encoding='utf-8').read().splitlines()
    kept, removed = [], []
    for line in lines:
        path = line.strip()
        if path in headers:
            removed.append((path, 'header function'))
        elif path in members:
            removed.append((path, 'unit member'))
        else:
            kept.append(line)
    for path, why in removed:
        print('remove  %-12s %s' % (why, path))
    print('%s: %d lines, %d removed (%d unit members, %d header functions), %d kept'
          % (os.path.relpath(GL_LIST, ROOT).replace(os.sep, '/'), len(lines), len(removed),
             sum(1 for _, w in removed if w == 'unit member'), sum(1 for _, w in removed if w != 'unit member'),
             len(kept)))
    if check:
        if removed:
            print('the /GL list still holds files that units or header functions cover: run cmake/prune-gl-list.py')
            return 1
        return 0
    if removed:
        io.open(GL_LIST, 'w', encoding='utf-8', newline='\n').write('\n'.join(kept) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
