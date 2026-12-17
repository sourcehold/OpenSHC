"""Compile variants of the span-4 wrapper with the build's own command (PCH, flags) plus /FAs, and compare one
function's code: does the definition, the declaration order, or the definition order decide its allocation?

    python wrapper_variants.py WRAPPER FUNCTION_MANGLED

WRAPPER is a generated unit wrapper that defines globals (build-RelWithDebInfo/function-visibility-units/unit_NNN.cpp);
the variants move its Globals includes and definitions around. Needs a configured build (PCH). Output goes to
build-RelWithDebInfo/data-probes.
"""
import io
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'reimplementation-helper', 'batch'))
import common  # noqa: E402

WT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
BD = os.path.join(WT, 'build-RelWithDebInfo')
HERE = os.path.join(BD, 'data-probes')
if not os.path.isdir(HERE):
    os.makedirs(HERE)


def flags():
    fm = io.open(BD + r'\CMakeFiles\OpenSHC.dll.dir\flags.make').read()
    get = lambda k: re.search(r'^%s = (.*)$' % k, fm, re.M).group(1)
    pch = BD + r'\CMakeFiles\OpenSHC.dll.dir\cmake_pch'
    return (get('CXX_DEFINES').split() + get('CXX_INCLUDES').split() + re.findall(r'/D "[^"]+"|\S+', get('CXX_FLAGS'))
            + ['/bigobj', '/Yu' + pch + '.hxx', '/Fp' + pch + '.cxx.pch', '/FI' + pch + '.hxx',
               '/Fd' + BD + '\\CMakeFiles\\OpenSHC.dll.dir\\'])


def body(asm, fn):
    m = re.search(r'^%s PROC.*?^%s ENDP' % (re.escape(fn), re.escape(fn)), asm, re.M | re.S)
    out = []
    for l in m.group(0).splitlines()[1:-1]:
        if l.startswith('\t') and l.strip() and not l.strip().startswith(';'):
            s = l.split(';')[0].strip()
            s = re.sub(r'\$L\w+|\$LN\w+', 'L', s)
            out.append(s)
    return out


def main(wrapper, fn):
    text = io.open(wrapper, encoding='utf-8').read()
    head, rest = text.split('// Globals this unit defines (cmake/data-visibility.txt):\n')
    defs_block, members = rest.split('// Members:\n')
    includes = [l for l in defs_block.splitlines() if l.startswith('#include')]
    defs = [l for l in defs_block.splitlines() if l.startswith('namespace')]
    decls = [l.replace('namespace OpenSHC { ', 'namespace OpenSHC { extern ') for l in defs]
    variants = {
        'B_defs_in_order': head + '\n'.join(includes + defs) + '\n' + members,
        'defs_reversed': head + '\n'.join(includes + defs[::-1]) + '\n' + members,
        'defs_at_end': head + members + '\n'.join(includes + defs) + '\n',
        'decls_in_order': head + '\n'.join(includes + decls) + '\n' + members,
        'includes_only': head + '\n'.join(includes) + '\n' + members,
        'includes_reversed': head + '\n'.join(includes[::-1]) + '\n' + members,
        'includes_shuffled': head + '\n'.join(includes[1::2] + includes[0::2]) + '\n' + members,
        'C_nothing': head + members,
    }
    env = common.build_env()
    env['PATH'] = os.pathsep.join([WT + r'\MSVC1400-SP1\VC\bin', WT + r'\MSVC1400-SP1\Common7\IDE', env['PATH']])
    cl = WT + r'\MSVC1400-SP1\VC\bin\cl.exe'
    res = {}
    for name, src in variants.items():
        p = os.path.join(HERE, name + '.cpp')
        io.open(p, 'w', encoding='utf-8', newline='\n').write(src)
        r = subprocess.run([cl, '/nologo', '/TP', '/c'] + flags() + ['/FAs', '/Fa' + os.path.join(HERE, name + '.asm'),
                            '/Fo' + os.path.join(HERE, name + '.obj'), p], cwd=BD, env=env, capture_output=True,
                           text=True)
        if r.returncode:
            print(name, 'FAILED', r.returncode, r.stdout[-1500:], r.stderr[-1500:])
            continue
        res[name] = body(io.open(os.path.join(HERE, name + '.asm'), errors='replace').read(), fn)
    base = res['B_defs_in_order']
    for name, b in res.items():
        same = b == base
        regs = [l for l in b if re.match(r'(mov|add) (ecx|edx), DWORD PTR \?DAT_TotalUnitValueLossesEnemyHistory', l)]
        print('%-18s %4d instr  identical to B: %-5s  %s' % (name, len(b), same, ' | '.join(regs[:3])))


if __name__ == '__main__':
    main(*sys.argv[1:])
