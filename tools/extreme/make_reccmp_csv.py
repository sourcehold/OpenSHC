"""make_reccmp_csv.py ORIGINAL_MAP EXTREME_MAP [--check] > reccmp/functions-extreme.csv

Writes reccmp's data source for the STRONGHOLDCRUSADEREXTREME target (reccmp/exe/reccmp-project.yml), so that the
sources need no Extreme markers. Both maps are linker maps of byte for byte builds (build-Original/EXE/OpenSHC.map,
build-ExtremeOriginal/EXE/OpenSHC.map): each STRONGHOLDCRUSADER marker in src is named by the symbol the Original build
has at its address, and that symbol's address in the Extreme build is its address in Stronghold_Crusader_Extreme.exe.
Where several symbols share an address (folded functions, strings), the one the marker's source names is taken, and of
the functions folded onto one address, the one whose marker is not FOLDED.
reccmp reads the STRONGHOLDCRUSADEREXTREME markers as well: they remain only where the CSV cannot name the item, for
what only Crusader Extreme has and for runtime data without a symbol in the map.

--check lists the STRONGHOLDCRUSADEREXTREME markers that the CSV gives another symbol (a wrong marker or row) and,
with --redundant, those it gives the same one or that are FOLDED onto an address it names (which can go).
"""
import os
import re
import sys

MARKER = re.compile(r'//\s*(FUNCTION|LIBRARY|GLOBAL|STRING|SYNTHETIC|VTABLE|TEMPLATE|STUB):\s*(STRONGHOLDCRUSADER'
                    r'(?:EXTREME)?)\s+(0x[0-9A-Fa-f]+)')
TYPES = {'FUNCTION': 'function', 'TEMPLATE': 'function', 'STUB': 'function', 'SYNTHETIC': 'function',
         'LIBRARY': 'library', 'GLOBAL': 'global', 'VTABLE': 'vtable'}
IDENT = re.compile(r'[A-Za-z_][A-Za-z_0-9]{2,}')


def read_map(path):
    at, where = {}, {}
    for line in open(path, errors='replace'):
        m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s', line)
        if m:
            name, addr = m.group(1), int(m.group(2), 16)
            at.setdefault(addr, []).append(name)
            where.setdefault(name, addr)
    return at, where


def alias(name):
    """/alternatename aliases (MatchAlias, the OS:: wrappers of the runtime): reccmp knows the real name."""
    return 'MatchAlias' in name or '@OS@OpenSHC@@' in name


def pick(kind, names, context):
    if kind == 'STRING':
        names = [n for n in names if n.startswith('??_C@')] or names
    names = sorted(set(names))
    if len(names) > 1:
        names.sort(key=lambda n: -len(set(IDENT.findall(n)) & context))
    if alias(names[0]):
        return next((n for n in names if not alias(n)), names[0])
    return names[0]


def row_type(kind, name):
    if kind in TYPES and kind not in ('GLOBAL', 'VTABLE'):
        return TYPES[kind]
    return ('widechar' if name.startswith('??_C@_1') else 'string' if name.startswith('??_C@_0') else
            'float' if name.startswith('__real@') else 'vtable' if name.startswith('??_7') else 'global')


def plain(typ, symbol):
    """The name reccmp gives a C function: _malloc -> malloc, _GetVersion@0 -> GetVersion."""
    if typ not in ('function', 'library') or symbol.startswith('?') or not symbol.startswith('_'):
        return ''
    return re.sub(r'@\d+$', '', symbol[1:])


def markers(root):
    for d, _, files in os.walk(root):
        for f in sorted(files):
            if f.endswith(('.cpp', '.hpp', '.h', '.c')):
                path = os.path.join(d, f)
                lines = open(path, encoding='utf-8', errors='replace').read().split('\n')
                for i, line in enumerate(lines):
                    m = MARKER.search(line)
                    if m:
                        context = set(IDENT.findall(' '.join(lines[i + 1:i + 6])))
                        yield path, i + 1, m.group(1), m.group(2), int(m.group(3), 16), context, ' FOLDED' in line


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    check = '--check' in sys.argv
    orig_at, _ = read_map(args[0])
    ext_at, ext_where = read_map(args[1])
    rows, problems, extreme_markers = {}, [], []
    for path, line, kind, target, addr, context, folded in markers('src'):
        if target == 'STRONGHOLDCRUSADEREXTREME':
            extreme_markers.append((path, line, kind, addr, context, folded))
            continue
        names = orig_at.get(addr)
        if not names:
            if check:
                problems.append('%s:%d: no symbol at 0x%08x in the Original build' % (path, line, addr))
            continue
        name = pick(kind, names, context)
        if name not in ext_where:
            continue  # not in Crusader Extreme
        # of the functions folded onto one address, the one whose marker is not FOLDED names it
        if not (folded and ext_where[name] in rows):
            rows[ext_where[name]] = (row_type(kind, name), name, addr)
    for path, line, kind, addr, context, folded in extreme_markers:
        names = ext_at.get(addr)
        if not names:
            if check:
                problems.append('%s:%d: no symbol at 0x%08x in the Extreme build' % (path, line, addr))
            continue
        name = pick(kind, names, context)
        if check and addr in rows and rows[addr][1] != name and rows[addr][1] not in names:
            problems.append('%s:%d: 0x%08x is %s, the CSV says %s' % (path, line, addr, name, rows[addr][1]))
        elif '--redundant' in sys.argv and addr in rows and (rows[addr][1] == name or folded):
            problems.append('redundant %s:%d' % (path, line))
    print('# reccmp data source for STRONGHOLDCRUSADEREXTREME: the functions and data of Stronghold_Crusader_Extreme.exe,')
    print('# each named by the decorated name of ours. Written by tools/extreme/make_reccmp_csv.py.')
    print('# original: the address in Stronghold Crusader.exe, which reccmp ignores and cmake/generate-openshc-sources.py')
    print('# --extreme orders the sources by.')
    print('address|type|symbol|name|original')
    for addr, (typ, name, original) in sorted(rows.items()):
        print('0x%08x|%s|%s|%s|0x%08x' % (addr, typ, name, plain(typ, name), original))
    for p in problems:
        print(p, file=sys.stderr)


if __name__ == '__main__':
    main()
