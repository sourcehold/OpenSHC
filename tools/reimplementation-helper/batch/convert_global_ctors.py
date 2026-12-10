"""Turn a class's Constructor_* member into a real C++ constructor and let the compiler generate its global initializers.

In the original, every global object of a class with a constructor is set up by a tiny compiler-generated function
(its "dynamic initializer", around 0x0059A000-0x0059CFFF) that loads the global's address into ecx, calls the
constructor and, if the class has a destructor, registers a second tiny function with atexit (around 0x0059D000).
The codebase writes both by hand today: Init::Constructor_<Global> and Meta::Destructor_<Global>. This tool replaces
them with the C++ the original developers wrote, a global defined with constructor arguments, and marks the generated
functions with SYNTHETIC markers so reccmp still compares them.

usage:
    convert_global_ctors.py CLASS [--dry-run]

    CLASS is the class name as in its header, e.g. Menu, MenuModal, MenuView, DisplayElement.

It does, in order, and stops before changing anything if a step needs a human:
  1. Finds every Global/Init/*.cpp whose body is exactly "construct one CLASS global (and register its destructor)".
  2. Reads the original exe to see what the registered destructor does, for every global, and picks the destructor:
       - no global registers one         -> the class gets no destructor
       - the stub is a bare "ret"        -> an inline empty destructor:   ~CLASS() {}
       - the stub is "jmp DoNothing"     -> an out-of-line empty one, which the original linker folded into DoNothing
       - anything else                   -> stop: the destructor has a body; do this class by hand
  3. Edits CLASS.hpp: removes the dummy CLASS() {} and declares the destructor picked above; renames every
     "CLASS* Constructor_CLASS...(" member to "CLASS(", and removes their resolvers from CLASS.func.hpp.
  4. Renames the constructor definitions in their .cpp files and drops their final "return this;".
  5. Rewrites each Init file as the global's definition plus SYNTHETIC markers, and removes the hand-written
     Init::Constructor_* and Meta::Destructor_* functions (declaration, resolver and .cpp).
Afterwards it lists what it could not do: other callers of the constructor, and CLASS globals without an initializer.
Run syntax_check.py and build_parallel.py next (see docs/wiki/tutorials/global-constructors-tutorial.md).
"""

import argparse
import io
import os
import re
import struct
import subprocess
import sys

import common

ROOT = str(common.ROOT)
SRC = os.path.join(ROOT, 'src', 'OpenSHC')
EXE = os.path.join(ROOT, '_original', 'Stronghold Crusader.exe')
DO_NOTHING = 0x00469F10
DTOR_DIRS = {'Meta': 'Meta', 'Init': 'Global/Init'}  # where the hand-written atexit destructors live

INIT_BODY = re.compile(
    r'// FUNCTION: STRONGHOLDCRUSADER (?P<init>0x[0-9A-Fa-f]+)\s*void Init::\w+\(\)\s*\{\s*'
    r'MACRO_CALL_MEMBER\((?:[\w:]+::)?(?P<cls>\w+)_Func::(?P<ctor>Constructor_\w+), (?P<glob>\w+)::ptr\)\((?P<args>.*?)\);\s*'
    r'(?:MACRO_CALL\(OS_Func::_atexit\)\((?:Global::)?(?P<dtorns>Meta|Init)_Func::(?P<dtor>\w+)::get\(\)\);\s*)?\}', re.S)
INIT_NAME = re.compile(r'void Init::(\w+)\(\)')


def read(path):
    return io.open(path, encoding='utf-8', newline='').read()


def write(path, text):
    io.open(path, 'w', encoding='utf-8', newline='').write(text)


def die(msg):
    sys.exit('STOP: ' + msg)


# --- the original exe ---------------------------------------------------------------------------------------------

def exe_reader():
    data = open(EXE, 'rb').read()
    pe = struct.unpack_from('<I', data, 0x3C)[0]
    nsec, opt = struct.unpack_from('<H', data, pe + 6)[0], struct.unpack_from('<H', data, pe + 20)[0]
    base = struct.unpack_from('<I', data, pe + 52)[0]
    secs = [struct.unpack_from('<III', data, pe + 24 + opt + 40 * i + 12) for i in range(nsec)]

    def read_at(addr, n):
        rva = addr - base
        for va, size, raw in secs:
            if va <= rva < va + size:
                return data[raw + rva - va: raw + rva - va + n]
        raise ValueError(hex(addr))
    return read_at


def destructor_kind(read_at, addr, glob_addr):
    """'ret', 'folded' (mov ecx, global; jmp DoNothing) or 'body'."""
    b = read_at(addr, 10)
    if b[:1] == b'\xc3':
        return 'ret'
    if b[:1] == b'\xb9' and struct.unpack_from('<I', b, 1)[0] == glob_addr and b[5:6] == b'\xe9':
        if addr + 10 + struct.unpack_from('<i', b, 6)[0] == DO_NOTHING:
            return 'folded'
    return 'body'


# --- source lookups -----------------------------------------------------------------------------------------------

def find_one(pattern, where):
    hits = []
    for d, _, files in os.walk(where):
        hits += [os.path.join(d, f) for f in files if re.match(pattern, f)]
    return hits


def global_info(glob):
    """(type, game address, fully qualified type) of a global from its Globals header."""
    path = os.path.join(SRC, 'Globals', glob + '.hpp')
    s = read(path)
    m = re.search(r'MACRO_STRUCT_RESOLVER\((\w+), \w+, Address::SHC_3BB0A8C1_0x([0-9A-Fa-f]+)\) %s;' % glob, s)
    if not m:
        die('%s does not declare %s with MACRO_STRUCT_RESOLVER' % (path, glob))
    u = re.search(r'using (OpenSHC::[\w:]*::%s);' % m.group(1), s)
    return m.group(1), int(m.group(2), 16), u.group(1) if u else None


def destructor_defined(cls, where):
    return any(re.search(r'\b%s::~%s\(\)' % (cls, cls), read(p)) for p in find_one(r'.*\.cpp$', where))


def marker_address(path, ns, name):
    m = re.search(r'// FUNCTION: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)\s*void %s::%s\(\)' % (ns, name), read(path))
    return int(m.group(1), 16) if m else None


def qualify(args):
    """Init files live in namespace OpenSHC::Global; the definition lives at file scope, so qualify each name."""
    def fix(m):
        continued = args[:m.start()].rstrip().endswith('::')  # a name wrapped onto the next line
        if continued or m.group(1) in ('OpenSHC', 'StructResolver', 'Address', 'std'):
            return m.group(0)
        return 'OpenSHC::' + m.group(0)
    return re.sub(r'(?<![\w:])([A-Za-z_]\w*)::', fix, args)


def embedding_headers(cls):
    """Headers that hold a CLASS by value as a member; that member needs CLASS's empty default constructor."""
    member = re.compile(r'^\s+%s \w+(\[[^]]*\])*;' % cls, re.M)
    return [p for p in find_one(r'.*\.hpp$', SRC) if os.path.basename(p) != cls + '.hpp' and member.search(read(p))]


def synthetic(addr, name):
    """A SYNTHETIC marker; reccmp reads the name from the next line only, so clang-format must not wrap it."""
    marker = "// SYNTHETIC: STRONGHOLDCRUSADER 0x%08X\n// `%s'\n" % (addr, name)
    if len("// `%s'" % name) > 120:
        marker = '// clang-format off\n' + marker + '// clang-format on\n'
    return '\n' + marker


def remove_declarations(ns_base, names):
    """Remove `void __cdecl NAME();` from NS.hpp and its MACRO_FUNCTION_RESOLVER from NS.func.hpp."""
    for path, pattern, repl in (
            (ns_base + '.hpp', r'\n[ \t]*void __cdecl %s\(\);', ''),
            (ns_base + '.func.hpp', r'\n[ \t]*MACRO_FUNCTION_RESOLVER\((?:(?!MACRO_FUNCTION_RESOLVER).)*?::%s\)\s*%s;\n', '\n')):
        s = read(path)
        for n in names:
            s, k = re.subn(pattern.replace('%s', re.escape(n)), repl, s, flags=re.S)
            if k != 1:
                die('expected one declaration of %s in %s, found %d' % (n, path, k))
        write(path, s)
        common.format_file(path)


# --- the conversion -----------------------------------------------------------------------------------------------

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cls')
    ap.add_argument('--dry-run', action='store_true', help='report what would change, change nothing')
    a = ap.parse_args()
    cls = a.cls
    read_at = exe_reader()

    # 1. the Init files of this class
    inits = []
    init_dir = os.path.join(SRC, 'Global', 'Init')
    for f in sorted(os.listdir(init_dir)):
        path = os.path.join(init_dir, f)
        if not f.endswith('.cpp'):
            continue
        s = read(path)
        m = INIT_BODY.search(s)
        if not m or m.group('cls') != cls:
            continue
        typ, gaddr, full = global_info(m.group('glob'))
        if typ != cls:
            die('%s constructs %s, whose declared type is %s' % (f, m.group('glob'), typ))
        if full is None:
            die('Globals/%s.hpp has no "using OpenSHC::...::%s;" to take the full class name from' % (m.group('glob'), cls))
        inits.append(dict(path=path, file=f, src=s, name=INIT_NAME.search(s).group(1), init=int(m.group('init'), 16),
                          ctor=m.group('ctor'), glob=m.group('glob'), gaddr=gaddr, full=full, args=m.group('args'),
                          dtor=m.group('dtor'), dtorns=m.group('dtorns')))
    if not inits:
        die('no Global/Init/*.cpp constructs a %s global' % cls)
    full = inits[0]['full']

    # 2. the destructor, from the original
    kinds = set()
    for i in inits:
        if i['dtor']:
            i['dtor_dir'] = DTOR_DIRS[i['dtorns']]
            meta_cpp = os.path.join(SRC, i['dtor_dir'], i['dtor'] + '.cpp')
            i['dtor_addr'] = marker_address(meta_cpp, i['dtorns'], i['dtor'])
            if i['dtor_addr'] is None:
                die('no FUNCTION marker for %s::%s in %s' % (i['dtorns'], i['dtor'], meta_cpp))
            kinds.add(destructor_kind(read_at, i['dtor_addr'], i['gaddr']))
    if 'body' in kinds:
        die('a %s destructor stub does more than return; convert this class by hand' % cls)
    if len(kinds) > 1 or (kinds and len([i for i in inits if i['dtor']]) != len(inits)):
        die('the %s globals disagree about their destructor (%s); convert this class by hand' % (cls, kinds or 'some none'))
    dtor = kinds.pop() if kinds else 'none'

    hpp = find_one(r'^%s\.hpp$' % cls, SRC)
    hpp = [h for h in hpp if os.sep + 'Globals' + os.sep not in h]
    if len(hpp) != 1:
        die('expected one %s.hpp, found %s' % (cls, hpp))
    hpp = hpp[0]
    print('%s (%s): %d globals, destructor: %s' % (cls, full, len(inits), dtor))
    embedders = embedding_headers(cls)
    for e in embedders:
        print('  kept the empty default constructor: %s holds a %s member' % (os.path.relpath(e, ROOT), cls))
    if a.dry_run:
        for i in inits:
            print('  %-50s 0x%08X  %s' % (i['file'], i['init'], i['dtor'] or ''))
        return

    # 3. the class header and the constructor resolvers
    h = read(hpp)
    if not embedders:
        h = re.sub(r'\n[ \t]*%s\(\) \{\};?' % cls, '', h)
    dtor_decl = {'none': '', 'ret': '        ~%s() {}\n' % cls, 'folded': '        ~%s();\n' % cls}[dtor]
    h, k = re.subn(r'[ \t]*~%s\(\) \{\};?\n' % cls, dtor_decl, h)
    if k == 0 and dtor_decl and ('~%s(' % cls) not in h:
        h = re.sub(r'(\n[ \t]*public:\n)(?=(?:(?!\n[ \t]*(?:public|private|protected):).)*%s\()' % cls,
                   r'\1' + dtor_decl, h, count=1, flags=re.S)
    ctor_names = re.findall(r'%s\* (Constructor_\w+)\(' % cls, h)
    h = re.sub(r'[ \t]*// Constructor\n', '', h)
    for n in ctor_names:
        h = h.replace('%s* %s(' % (cls, n), '%s(' % cls)
    h = re.sub(r'\n([ \t]*)(%s\((?:\w+::)*\w+ \w+\);)' % cls, r'\n\1explicit \2', h)
    write(hpp, h)
    func_hpp = hpp[:-4] + '.func.hpp'
    if ctor_names and os.path.exists(func_hpp):
        s = read(func_hpp)
        for n in ctor_names:
            s, k = re.subn(r'\n[ \t]*MACRO_FUNCTION_RESOLVER\((?:(?!MACRO_FUNCTION_RESOLVER).)*?&%s::%s\)\s*%s;\n' % (cls, n, n),
                           '\n', s, flags=re.S)
            if k != 1:
                die('expected one resolver for %s in %s' % (n, func_hpp))
        write(func_hpp, s)
        common.format_file(func_hpp)

    # 4. the constructor definitions
    touched = []
    for n in ctor_names:
        for path in find_one(r'^%s\.cpp$' % n, os.path.dirname(hpp)):
            s = read(path)
            s = s.replace('%s* %s::%s(' % (cls, cls, n), '%s::%s(' % (cls, cls))
            s = re.sub(r'\n[ \t]*return this;\n([ \t]*\}\s*\n)', r'\n\1', s, count=1)
            if dtor == 'folded' and not destructor_defined(cls, os.path.dirname(hpp)):
                # before the first closing brace in column 0, which closes the namespaces
                end = s.index('\n}', s.index('%s::%s(' % (cls, cls)))
                s = s[:end] + ('\n\n    // The original folds this empty body with every other empty function into '
                               'Global::DoNothing (0x00469F10).\n'
                               '    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED\n'
                               '    %s::~%s() {}\n' % (cls, cls)) + s[end:]
            write(path, s)
            touched.append(path)

    # 5. the globals
    drop_includes = re.compile(r'#include "(?:\.\./Init\.func\.hpp|OpenSHC/Meta\.func\.hpp|OpenSHC/OS\.func\.hpp|'
                               r'OpenSHC/[\w/]*/%s\.func\.hpp)"\n' % cls)
    removed_meta = []
    for i in inits:
        includes = ''.join(drop_includes.sub('', l) for l in re.findall(r'#include "[^"]+"\n', i['src']))
        args = qualify(i['args'])
        has_dtor = i['dtor'] is not None
        what = 'Its dynamic initializer (0x%08X)' % i['init']
        what += ' and the destructor it registers with atexit (0x%08X) are' % i['dtor_addr'] if has_dtor else ' is'
        out = includes + '\n'
        out += '// Defines the %s instance. %s generated by the compiler from this definition.\n' % (i['glob'], what)
        out += 'template <>\n%s StructResolver::Instance<%s, Address::SHC_3BB0A8C1_0x%08X>::instance(%s);\n' % (
            full, full, i['gaddr'], args)
        inst = "StructResolver::Instance<%s,%d>::instance" % (full, i['gaddr'])
        out += synthetic(i['init'], "dynamic initializer for '%s'" % inst)
        if has_dtor:
            out += synthetic(i['dtor_addr'], "dynamic atexit destructor for '%s'" % inst)
            removed_meta.append((i['dtor_dir'], i['dtor']))
        write(i['path'], out)
    remove_declarations(os.path.join(SRC, 'Global', 'Init'), [i['name'] for i in inits])
    for d in sorted(set(d for d, _ in removed_meta)):
        names = [n for dd, n in removed_meta if dd == d]
        remove_declarations(os.path.join(SRC, *d.split('/')), names)
        subprocess.check_call(['git', 'rm', '-q', '--'] + ['src/OpenSHC/%s/%s.cpp' % (d, n) for n in names], cwd=ROOT)
    for path in touched + [hpp] + [i['path'] for i in inits]:
        common.format_file(path)
    print('converted %d globals, removed %d hand-written destructors' % (len(inits), len(removed_meta)))

    # what is left for a human
    others = subprocess.run(['git', 'grep', '-l', '-E', r'(%s)\b' % '|'.join(ctor_names or ['Constructor_' + cls]),
                             '--', 'src', ':!src/precomp/addresses-*'], cwd=ROOT, capture_output=True, text=True).stdout.split()
    if others:
        print('\nstill using the old constructor name, fix by hand:')
        for o in others:
            print('  ' + o)
    done = set(i['glob'] for i in inits)
    defined = ''.join(read(os.path.join(init_dir, f)) for f in os.listdir(init_dir) if f.endswith('.cpp'))
    rest = [g[:-4] for g in os.listdir(os.path.join(SRC, 'Globals')) if g.endswith('.hpp') and g[:-4] not in done
            and re.search(r'MACRO_STRUCT_RESOLVER\(%s,' % cls, read(os.path.join(SRC, 'Globals', g)))
            and ('_0x%08X>::instance(' % global_info(g[:-4])[1]) not in defined]
    if rest:
        print('\n%s globals without an initializer here (they need a constructor call too, or stay data):' % cls)
        for g in sorted(rest):
            print('  ' + g)


if __name__ == '__main__':
    main()
