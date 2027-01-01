"""Compile ONE source file and diff its code against the original function, in seconds.

usage: quick_diff.py FILE.cpp... [-q] [-s] [-d] [-r] [-l] [--structural] [--targets] [--name FUNCTION] [--runs N | --sbs [A-B]]

Compiles each file with a DLL compile command plus /FA (no link, no reccmp), disassembles the original function
at the file's `// FUNCTION:` address straight from `_original/` with capstone, normalizes both streams (globals,
call/jump targets and esp slots become tokens) and prints a difflib ratio and a unified diff (- original, + ours).
`-q` prints the ratio only; `-s` keeps `[esp + N]` offsets instead of collapsing them to one token, for chasing
stack-slot assignment (declaration order) once everything else matches. `-d` writes a branch target as `Lf` or `Lb`
(forward/backward) instead of `L`: a layout where the same block copy exists on both sides but the jumps reach a
different one scores 1.0000 without it and ~97% in reccmp.

For a large function whose gap is still structural, register names are noise that hides where the blocks
disagree. `-r` replaces every register with `R` before diffing (and prints that ratio as `reg`), `-l` tags each
of our lines with the source line it came from, `--runs N` lists only the mismatching runs of at least N lines
together with the source lines they cover - the list of places to work on, biggest first in practice - and
`--sbs A-B` prints the aligned streams side by side for original instructions A..B (all of them without a range),
our source line in the last column. All three imply `-r`.

`--targets` lists the branches that sit at matching places but land on different instructions. The diff folds
every label to `L` and cannot show that; a tail merged into another copy changes the regions the scheduler works
on, and with them the order of the instructions around the label (msvc-backend.md, "Where a callee-saved `pop`
lands").

`--structural` adds `structural_diff.py`'s tiers for the same compile - `kind` (mnemonics only), `shape`
(registers and constants anonymised) and `delta` (per-mnemonic count mismatches, listed) - and prints the diff on
the anonymised `shape` lines, so what is left reads as instructions rather than as register names. Unlike
`structural_diff.py`, which only scores files in the build list, this takes any file, so it scores a variant
before it replaces the source. Rank by delta first and kind second: the ratio is dominated by register naming and
can rise while the structure gets worse.

This is a triage loop, not the score: it is stricter than reccmp about register names and looser about stack
offsets and constants, so confirm a 1.0000 with `reccmp_report.py --run`. Unlike reccmp it shows the *whole*
original function - reccmp cuts the original stream at the length of our function, which hides the original's
tail whenever ours is shorter. Needs capstone and a configured build directory. Do not run it while a build is
running: both write the same PDB.
"""
import difflib
import json
import os
import re
import struct
import subprocess
import sys

import capstone

import common

if os.name != 'nt':
    # wine path mapping and the preset's compiler environment; importing it builds nothing
    import build_parallel

# set by main() (or, for -s / -d / --name, by the command line of a script importing this one, as
# quick_gl.py does); a module importing this one otherwise gets the defaults
keep_slots = '-s' in sys.argv
keep_direction = '-d' in sys.argv
# --name NAME: diff that function of a file holding several `// FUNCTION:` markers (default: the first)
want = sys.argv[sys.argv.index('--name') + 1] if '--name' in sys.argv[:-1] else None
ROOT = str(common.ROOT).replace(chr(92), '/')
os.chdir(ROOT)
ENV = common.build_env()
ENV['PATH'] = os.path.join(ROOT, 'MSVC1400-SP1', 'Common7', 'IDE') + os.pathsep + ENV['PATH']
cc = json.load(open(str(common.BUILD_DIR / 'compile_commands.json')))
cands = [e for e in cc if 'OpenSHC.exe.dir' in e['command'] and '/src/OpenSHC/' in e['file'].replace(chr(92), '/')]
# a /GL object writes no /FA listing, so take the command of a file outside cmake/compiler-flags-gl.txt
base = ([e for e in cands if ' /GL' not in e['command']] or cands)[0]
base = dict(base, command=base['command'].replace(' /GL', ''))
# QD_OUT picks the output folder, so concurrent runs (quick_reorder.py) do not share x.asm
out = ROOT + '/' + common.BUILD_DIR.as_posix() + '/batch/' + os.environ.get('QD_OUT', 'quick')
os.makedirs(out, exist_ok=True)

image = common.original_image()
d = image.data
# module-level so quick_gl.py can point the disassembler at its own DLL by replacing d, ibase and secs
ibase = image.image_base
secs = image.sections
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
REGISTER_RE = re.compile(r'\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp)\b')
# control flow of the last `orig()` / `ours()` result, one entry per instruction and parallel to it:
# orig_flow (address, branch target address or None), our_flow (labels defined here, branch target label or None),
# our_lines the source line each of our instructions came from
orig_flow = []
our_flow = []
our_lines = []


def off(va):
    r = va - ibase
    for vs, vaddr, rs, rp in secs:
        if vaddr <= r < vaddr + max(vs, rs):
            return r - vaddr + rp


def num(m):
    v = int(m.group(0), 16) if m.group(0).lower().startswith('0x') else int(m.group(0))
    if v >= 0x80000000:
        return '-' + hex(0x100000000 - v)
    return 'G' if v >= 0x400000 else hex(v)


def pads_to(jmp):
    """True if `jmp` only skips padding: a direct forward jump over nothing but nop-equivalents."""
    try:
        t = int(jmp.op_str, 16)
    except ValueError:
        return False
    start = jmp.address + jmp.size
    if not start < t <= start + 15:
        return False
    o = off(start)
    a = start
    for p in md.disasm(d[o:o + (t - start)], start):
        if not (p.mnemonic in ('nop', 'int3') or p.mnemonic == 'lea' and re.match(r'(\w+), \[\1\]$', p.op_str)
                or p.mnemonic == 'mov' and p.op_str == 'edi, edi'):
            return False
        a = p.address + p.size
    return a == t


def orig(va):
    o = off(va)
    res = []
    prev = None
    end = va
    # function ends at first int3/padding after ret/jmp once no pending forward jump target lies beyond
    maxtarget = va
    del orig_flow[:]
    for i in md.disasm(d[o:o + 20000], va):
        if prev in ('ret', 'jmp') and i.address > maxtarget and (i.mnemonic in ('int3', 'nop') or i.address % 16 == 0 and i.mnemonic == 'int3'):
            break
        if prev in ('ret', 'jmp') and i.address > maxtarget:
            break
        s = i.mnemonic + ' ' + i.op_str
        target = None
        if i.mnemonic.startswith('j') or i.mnemonic == 'call':
            try:
                t = int(i.op_str, 16)
                if i.mnemonic != 'call' and va <= t < va + 20000:
                    maxtarget = max(maxtarget, t)
                    target = t
                    s = i.mnemonic + (' L' if not keep_direction else ' Lf' if t > i.address else ' Lb')
                else:
                    s = i.mnemonic + ' F'
            except ValueError:
                # an indirect jump through a table: `jmp dword ptr [ecx*4 + 0x41c9d0]` - the table
                # address is a global like any other. Its entries are targets too: a case block that
                # is reached only through the table would otherwise end the function early.
                table = re.search(r'\*4 \+ (0x[0-9a-f]+)\]', i.op_str)
                if i.mnemonic == 'jmp' and table:
                    entry = int(table.group(1), 16)
                    for _ in range(1024):
                        eo = off(entry)
                        if eo is None:
                            break
                        t = struct.unpack_from('<I', d, eo)[0]
                        if not va <= t < min(va + 20000, int(table.group(1), 16)):
                            break
                        maxtarget = max(maxtarget, t)
                        entry += 4
                s = re.sub(r'0x[0-9a-f]+|\b\d+\b', num, s)
                s = re.sub(r'(\w+) [+] G\b', r'\1 + G', s)
        else:
            s = re.sub(r'0x[0-9a-f]+|\b\d+\b', num, s)
            s = re.sub(r'(\w+) [+] G\b', r'\1 + G', s)
        if i.mnemonic == 'nop' or s.startswith('lea ') and re.match(r'lea (\w+), \[\1\]$', s) or s in ('mov edi, edi',):
            prev = prev
            continue
        if i.mnemonic == 'jmp' and pads_to(i):
            # MSVC aligns a loop head by jumping over its padding (`eb 03` + `lea ecx, [ecx]`); our
            # listing writes that whole run as `npad N`, which is dropped on our side
            continue
        res.append(s.strip())
        orig_flow.append((i.address, target))
        prev = i.mnemonic
    return res


def win_path(path):
    """A path as the compiler sees it: unchanged on Windows, mapped into the wine prefix elsewhere.

    Under wine a bare `/home/...` reads as a compiler switch, so every path handed to cl.exe has
    to be spelled with its drive letter.
    """
    return path if os.name == 'nt' else build_parallel.native_to_win(path)


def run_under_wine(cmd):
    """Run one compile command line through wine, the way build.bat would see it.

    The command is a single Windows command line from compile_commands.json, so it goes through a
    batch file rather than being split into argv here. cl.exe needs the preset's environment
    (INCLUDE, and PATH as WINEPATH) to find its headers and mspdb80.dll. Output goes to a file, not
    a pipe: the long-lived mspdbsrv.exe can inherit and hold a pipe open.
    """
    bat = out + '/x.bat'
    log = out + '/x.log'
    with open(bat, 'w') as fh:
        fh.write('@echo off\r\n' + cmd + '\r\n')
    env = build_parallel.preset_environment()
    env.setdefault('WINEDEBUG', '-all')
    cwd = build_parallel.win_to_native(base['directory'])
    with open(log, 'w') as fh:
        code = subprocess.run(['wine', 'cmd', '/c', win_path(bat)], cwd=str(cwd) if cwd else None, env=env,
                              stdout=fh, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL).returncode
    return subprocess.CompletedProcess(cmd, code, open(log, errors='replace').read(), '')


def ours(f, cls, name):
    cmd = base['command']
    cmd = re.sub(r'/Fo\S+', lambda m: '/Fo' + win_path(out + '/x.obj') + ' /FA /Fa' + win_path(out + '/x.asm'), cmd)
    cmd = re.sub(r'-c \S+$', lambda m: '-c ' + win_path(f), cmd)
    # QD_FLAGS: extra compiler switches, put before `-c` so they override the build's (flag experiments).
    # QD_NOPCH=1 compiles without the precompiled header (the header is still force-included): with it the
    # compiler ignores optimisation switches that differ from the ones the header was built with (C4653).
    if os.environ.get('QD_NOPCH'):
        cmd = re.sub(r' /(?:Yu|Fp)' + chr(92) + 'S+', '', cmd)
    if os.environ.get('QD_FLAGS'):
        cmd = cmd.replace(' -c ', ' ' + os.environ['QD_FLAGS'] + ' -c ', 1)
    if os.name == 'nt':
        r = subprocess.run(cmd, cwd=base['directory'], env=ENV, capture_output=True, text=True)
    else:
        r = run_under_wine(cmd)
    if r.returncode:
        print('\n'.join(l for l in r.stdout.splitlines() if 'error' in l) or r.stdout[-500:])
        return None
    txt = open(out + '/x.asm', errors='replace').read()
    m = re.search(r'^(\?%s@%s@\S+) PROC.*?\n(.*?)^\1 ENDP' % (name, cls), txt, re.S | re.M)
    if not m:
        print('no code found for %s::%s' % (cls, name))
        return None
    res = []
    # `_x$ = -16` lines define each local's offset; `_x$[esp+44H]` then means [esp + 0x44 - 16], and in a function
    # with an ebp frame `_x$[ebp]` means [ebp - 16]
    pre = txt[txt.rfind('_TEXT	SEGMENT', 0, m.start()):m.start()]
    slots = {k: int(v) for k, v in re.findall(r'^(\w+\$\w*|tv\d+) = (-?\d+)', pre, re.M)}

    def slot(mm):
        base = slots.get(mm.group(1))
        index = mm.group(2)      # `edi*8` in `_arr$[esp+edi*8+112]`, the indexed form of a local array
        off = (int(mm.group(3)[:-1], 16) if mm.group(3).endswith('H') else int(mm.group(3))) if mm.group(3) else 0
        # a hex offset keeps its sign in the first character: int('+1cH'[:-1], 16) handles it
        v = off if base is None else base + off
        idx = ' + ' + index.replace('*', '*0x') + '' if index else ''
        idx = re.sub(r'\*0x(\d+)', lambda m: '*' + hex(int(m.group(1))), idx)
        return '[' + mm.group(0).split('[')[1][:3] + idx + (' + ' + hex(v) if v >= 0 else ' - ' + hex(-v)) + ']'
    del our_lines[:]
    del our_flow[:]
    line = 0
    labels = []
    for l in m.group(2).splitlines():
        lm = re.match(r';\s*Line\s+(\d+)', l)
        if lm:
            line = int(lm.group(1))
            continue
        l = l.split(';')[0].strip()
        lab = re.match(r'^(\$\w+@\w+):', l)
        if lab:
            labels.append(lab.group(1))
            continue
        if not l or l.endswith(':') or re.match(r'^\w+\$\w* = ', l) or l.startswith('npad') or l.startswith('$') or l.startswith('DD') or l.startswith('DB') or l.startswith('_'):
            continue
        l = l.replace('\t', ' ')
        l = re.sub(r'(\w+\$\w*|tv\d+)\[e[sb]p(?:\+(\w+\*\d+))?(?:([+-][0-9a-fA-F]+H|[+-]\d+))?\]', slot, l)
        op = l.split(' ')[0]
        target = None
        if op.startswith('j') and 'DWORD PTR' not in l:
            mt = re.search(r'(\$\w+@\w+)', l)
            target = mt.group(1) if mt else None
            l = op + (' L' if '$' in l else ' F')
        elif op == 'call':
            l = 'call F'
        else:
            l = re.sub(r'OFFSET ', '', l)
            # a switch's byte and jump tables: `$LN38@f[edi]` and `$LN45@f[ecx*4]` are `[edi + G]`, `[ecx*4 + G]`
            l = re.sub(r'\$LN\d+@\w+\[([^\]]+)\]', r'[\1 + G]', l)
            l = re.sub(r'\?[\w?$@]+', 'G', l)
            l = re.sub(r'_\w+\$\[', '[', l)
            l = re.sub(r'\b([0-9a-f]+)H\b', lambda m: hex(int(m.group(1), 16)), l)
            l = re.sub(r'(?<![\w])\d+\b', lambda m: hex(int(m.group(0))), l)
            # the original side turns any number >= 0x400000 into G (it lies inside the image), so a
            # struct offset that large (`[ecx + 0x53f070]`, TileMapState::moats) must become G here too
            l = re.sub(r'\b0x([0-9a-f]{6,})\b', lambda m: 'G' if int(m.group(1), 16) >= 0x400000 else m.group(0), l)
            # x87: MASM writes `fmulp ST(2), ST(0)` and `fmul QWORD PTR __real@3ff0...`; capstone
            # (the original side) writes `fmulp st(2)` and `fmul qword ptr [0x5b1234]` -> `[G]`.
            # QWORD before WORD, or the latter leaves `Qword ptr` behind.
            l = l.replace('QWORD PTR', 'qword ptr').replace('TBYTE PTR', 'tbyte ptr').replace('ST(', 'st(')
            l = l.replace('DWORD PTR', 'dword ptr').replace('WORD PTR', 'word ptr').replace('BYTE PTR', 'byte ptr')
            l = re.sub(r'(qword|dword|tbyte) ptr __real@[0-9a-fA-Fx]+', lambda m: m.group(1) + ' ptr [G]', l)
            l = re.sub(r'^(f\w+) (st\((?:0x)?\d+\)), st\((?:0x)?0\)$', lambda m: m.group(1) + ' ' + m.group(2), l)
            l = re.sub(r'G\[(.*?)\]', r'[\1+G]', l)
            l = re.sub(r'G\+0x[0-9a-f]+', 'G', l)
            l = re.sub(r'\[(.*?)\+G\+0x[0-9a-f]+\]', r'[\1+G]', l)
            l = re.sub(r'\[(.*?)\+0x[0-9a-f]+\+G\]', r'[\1+G]', l)
            l = re.sub(r'\[(.*?)\+G\]', r'[\1 + G]', l)
            l = re.sub(r'\[([^\]]*)\]', lambda m: '[' + re.sub(r'(?<=\w)([+-])(?=\w)', r' \1 ', m.group(1)) + ']', l)
            l = re.sub(r'ptr \[G\]', 'ptr [G]', l)
            l = re.sub(r'(dword|word|byte) ptr G\b', r'\1 ptr [G]', l)
            l = re.sub(r'^imul (\w+), (-?0x[0-9a-f]+|-?\d+)$', r'imul \1, \1, \2', l)
            l = re.sub(r'^lea (\w+), dword ptr ', r'lea \1, ', l)
        res.append(l.strip())
        our_lines.append(line)
        our_flow.append((labels, target))
        labels = []
    return res


def canon(s):
    # esp-relative slots and globals compare loosely
    # x87 two-operand forms: capstone writes `fadd st(0), st(0)` / MASM `fadd ST(0)`, and MASM
    # `fsubr ST(0), ST(1)` / capstone `fsubr st(1)` - fold both to the one-operand spelling
    s = re.sub(r'^(f\w+) st\((?:0x)?0\), (st\(\w+\))$', lambda m: m.group(1) + ' ' + m.group(2), s)
    s = re.sub(r'^(f\w+) (st\(\w+\)), st\((?:0x)?0\)$', lambda m: m.group(1) + ' ' + m.group(2), s)
    if not keep_slots:
        s = re.sub(r'\[esp( [+-] 0x[0-9a-f]+)?\]', '[esp+N]', s)
    s = re.sub(r'tv\d+\[', '[', s)
    s = re.sub(r'_\w+\$\w*\[', '[', s)
    s = 'ret' if s == 'ret 0x0' else s      # MASM writes `ret 0` for a plain `ret`
    s = re.sub(r'\*0x([0-9a-f]+)\b', lambda m: '*%d' % int(m.group(1), 16), s)   # `[ecx*0x4 + G]` -> `[ecx*4 + G]`
    s = s.replace('mov eax, G', 'mov eax, 0x51eb851f') if s == 'mov eax, G' else s
    s = re.sub(r'\[(\w+)\*(\d) [+] G\]', r'[\1*\2 + G]', s)
    return s


def streams(f):
    """(original, ours) normalized instruction lists for one source file."""
    src = open(f, encoding='utf-8').read()
    # the definition follows the marker: `Type Class::name(` for a method, `Type name(` for a
    # free function, in which case the mangled scope is the innermost enclosing namespace.
    # With --name, the marker of that function is used instead of the first one in the file.
    # (the marker of the other target can stand between the marker and the definition)
    marker = (r'FUNCTION: %s (0x[0-9A-Fa-f]+)[^\n]*\n(?:\s*// FUNCTION:[^\n]*\n)*[^\n(]*?(?:(\w+)::)?(\w+)\('
              % common.TARGET_NAME)
    found = [m for m in re.finditer(marker, src) if want is None or m.group(3) == want]
    if not found:
        sys.exit('%s: no `// FUNCTION:` marker%s' % (f, '' if want is None else ' for ' + want))
    m = found[0]
    va = int(m.group(1), 16)
    cls, name = m.group(2), m.group(3)
    if cls is None:
        scopes = re.findall(r'^\s*namespace\s+(\w+)\s*\{', src[:m.start()], re.M)
        cls = scopes[-1] if scopes else r'\w+'
    b = ours(f, cls, name)
    return [canon(x) for x in orig(va)], (None if b is None else [canon(x) for x in b])


def register_canon(lines):
    return [REGISTER_RE.sub('R', x) for x in lines]


def mismatch_runs(a, b, lines, min_size):
    """(op, orig range, ours range, source line range) for every non-equal run of at least min_size lines."""
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == 'equal' or (i2 - i1) + (j2 - j1) < min_size:
            continue
        src = sorted(set(l for l in lines[j1:j2] if l))
        if src:
            where = '%d-%d' % (src[0], src[-1])
        else:
            # nothing of ours here: name the line our code continues with
            where = 'near %d' % (lines[min(j1, len(lines) - 1)] if lines else 0)
        yield op, (i1, i2), (j1, j2), where


def side_by_side(a_raw, b_raw, a, b, lines, first, last):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if i2 < first or i1 > last:
            continue
        for k in range(max(i2 - i1, j2 - j1)):
            x = a_raw[i1 + k] if i1 + k < i2 else ''
            y = b_raw[j1 + k] if j1 + k < j2 else ''
            ln = lines[j1 + k] if j1 + k < j2 else ''
            print('%-44s %s %-44s %s' % (x[:44], ' ' if op == 'equal' else '|', y[:44], ln))


def branch_targets(a, b, lines):
    """Print the branches that sit at matching places but land on different instructions. The diff folds
    every label to `L`, so a tail merged into another copy, or a jump into the middle of what is one block
    on the other side, is invisible in it - and it changes the regions the scheduler works on."""
    if len(orig_flow) != len(a) or len(our_flow) != len(b):
        print('targets: flow lists do not line up with the listings')
        return
    pair = {}
    # aligned on the mnemonics, so that a register difference does not unpair a line; a replaced run of
    # the same length on both sides is paired line by line as well
    ka, kb = [x.split()[0] for x in a], [x.split()[0] for x in b]
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, ka, kb, autojunk=False).get_opcodes():
        if op == 'equal' or op == 'replace' and i2 - i1 == j2 - j1:
            for k in range(i2 - i1):
                pair[i1 + k] = j1 + k
    at = dict((addr, i) for i, (addr, _) in enumerate(orig_flow))
    label = {}
    for j, (labels, _) in enumerate(our_flow):
        for name in labels:
            label[name] = j
    found = 0
    for i, j in sorted(pair.items()):
        to, tu = orig_flow[i][1], our_flow[j][1]
        if to is None or tu is None or to not in at or tu not in label:
            continue
        ti, tj = at[to], label[tu]
        if pair.get(ti) == tj:
            continue
        found += 1
        print('target  orig %5d %-8s -> %5d %-34s ours %5d -> %5d %-34s src %d' % (
            i + 1, a[i].split()[0], ti + 1, a[ti][:34], j + 1, tj + 1, b[tj][:34], lines[j]))
    print('targets: %d branch(es) land elsewhere' % found)


def main():
    global keep_slots, keep_direction, want
    argv = sys.argv[1:]
    runs = sbs = None
    want = None
    if '--name' in argv:
        k = argv.index('--name')
        want = argv[k + 1]
        del argv[k:k + 2]
    if '--runs' in argv:
        k = argv.index('--runs')
        runs = int(argv[k + 1])
        del argv[k:k + 2]
    if '--sbs' in argv:
        k = argv.index('--sbs')
        sbs = (0, 1 << 30)
        if k + 1 < len(argv) and re.match(r'^\d+-\d+$', argv[k + 1]):
            sbs = tuple(int(x) for x in argv[k + 1].split('-'))
            del argv[k + 1]
        del argv[k]
    flags = set(x for x in argv if x.startswith('-'))
    quiet = '-q' in flags
    keep_slots = '-s' in flags
    keep_direction = '-d' in flags
    tag_lines = '-l' in flags
    structural = '--structural' in flags
    targets = '--targets' in flags
    reg = '-r' in flags or tag_lines or runs is not None or sbs is not None
    files = [os.path.abspath(f) for f in argv if not f.startswith('-')]
    if not files:
        sys.exit(__doc__)
    for f in files:
        a, b = streams(f)
        if b is None:
            continue
        ratio = difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()
        head = '##### %s  ratio %.4f' % (os.path.basename(f), ratio)
        ca, cb = a, b
        if reg:
            ca, cb = register_canon(a), register_canon(b)
            head += '  reg %.4f' % difflib.SequenceMatcher(None, ca, cb, autojunk=False).ratio()
        print(head + '  orig %d ours %d' % (len(a), len(b)))
        if structural:
            # imported here: structural_diff imports this module in turn, through asm_streams
            import structural_diff
            m = structural_diff.measure(f, os.path.basename(f), None, pair=(a, b))
            print('kind %.4f  shape %.4f  delta %d  %s' % (
                m['kind'], m['shape'], m['delta'],
                ' '.join('%s %d/%d' % (k, n, o) for k, n, o in m['deltas'])))
            ca, cb = [structural_diff.shape(l) for l in a], [structural_diff.shape(l) for l in b]
        lines = list(our_lines)
        if targets:
            branch_targets(a, b, lines)
        if runs is not None:
            for op, (i1, i2), (j1, j2), where in mismatch_runs(ca, cb, lines, runs):
                print('%-7s orig %5d-%-5d ours %5d-%-5d  src %s' % (op, i1, i2, j1, j2, where))
        elif sbs is not None:
            side_by_side(a, b, ca, cb, lines, sbs[0], sbs[1])
        elif not tag_lines:
            if not quiet:
                for l in difflib.unified_diff(ca, cb, lineterm='', n=2):
                    if not l.startswith(('---', '+++')):
                        print(l)
        elif not quiet:
            # diff the untagged lines (a tag would stop every moved line from matching), print tagged ones
            shown = ['%-40s @%d' % (x, n) for x, n in zip(cb, lines)]
            sm = difflib.SequenceMatcher(None, ca, cb, autojunk=False)
            for group in sm.get_grouped_opcodes(2):
                i1, j1 = group[0][1], group[0][3]
                i2, j2 = group[-1][2], group[-1][4]
                print('@@ -%d,%d +%d,%d @@' % (i1 + 1, i2 - i1, j1 + 1, j2 - j1))
                for op, a1, a2, b1, b2 in group:
                    if op == 'equal':
                        for x in ca[a1:a2]:
                            print(' ' + x)
                        continue
                    for x in ca[a1:a2]:
                        print('-' + x)
                    for x in shown[b1:b2]:
                        print('+' + x)


if __name__ == '__main__':
    main()
