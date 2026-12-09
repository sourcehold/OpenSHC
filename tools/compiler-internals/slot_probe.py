"""Trace how c2 decides a function's stack slot order, for one GlobalRegAlloc invocation.

usage: slot_probe.py FILE.cpp --name FUNCTIONNAME     (preferred; invocation numbers drift between runs)
       slot_probe.py FILE.cpp --invocation N
       slot_probe.py FILE.cpp --find LOCALNAME      which invocation(s) hold that local

What it prints, and why each part matters (msvc-backend.md, "The slot tiebreak, decoded"):

* every `AddStackElement` (0x10be9190) call, in order, with the element's name, size, weight
  before the call, the caller, the tuple and opcode, and for an inline-asm tuple (opcode 0x2ce)
  whether the reference came from a nested set. `CollectStackElements` makes one call per operand
  reference while walking the tuple stream; the first call inserts the element by size, every
  later one adds 1 to its weight and moves it ahead of same-size elements with strictly lower
  weight. So the list ends up size ascending, weight descending, and among equal weights in the
  order the elements reached their final weight. An __asm block is a single tuple whose operand
  sets are: its def-set (every local that any __asm block of the function writes, if declared in a
  block that contains this one; iterated in name-hash order), its use-list (locals it reads, in
  reverse order of first mention), and the def-set again - each symbol counts once per set.
* the `symStackElements` list at `ColorStackElements` (0x10beaef0) entry, head to tail. Without
  the sort (below) this IS the slot order: head at the highest address.
* whether `QSortColors` ran. It runs only for frames over 0x80 bytes or functions with a /GS
  buffer; the (class, weight*1000/size) key that slot_map.py models never applies to a small
  frame without an array.
* the colour records after the (optional) sort: size, weight, class byte, alignment.

The record array is `Colort` (poi(0x10d0fa9c)), its count `numOfColors` (poi(0x10d0fa98)), the
element list head `symStackElements` (poi(0x10d0fab0)); an element's symbol is at +0, its size at
+0x20, weight at +0x38, next at +0x30, and the symbol's name is `da poi(sym+4)+1`. c2.pdb names
all of these. name_rank.cpp is a ready-made input for ranking candidate local names.
"""

import c2base
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                '..', 'reimplementation-helper', 'batch'))
import common

CDB = os.environ.get("OPENSHC_CDB") or r"C:\Program Files (x86)\Windows Kits\10\Debuggers\x86\cdb.exe"
GLOBAL_REG_ALLOC = '0x10c07350'
BEFORE_SORT = '0x10beb34f'
AFTER_SORT = '0x10beb354'
REC_BASE = '0x10d0fa9c'
REC_COUNT = '0x10d0fa98'
ELEM_HEAD = '0x10d0fab0'
ADD_STACK_ELEMENT = '0x10be9190'
COLOR_ENTRY = '0x10beaef0'

out = (common.ROOT / common.TMP / ('slotprobe' + ('_' + os.environ['QD_OUT'] if os.environ.get('QD_OUT') else ''))).resolve()
out.mkdir(parents=True, exist_ok=True)
BS = chr(92)
Q = chr(34)
EQ = BS + Q
NL = BS + BS + 'n'


def _rel(src):
    return os.path.relpath(os.path.abspath(src), str(common.ROOT)).replace('\\', '/')


def _lines(path):
    p = common.ROOT / path
    return [l.strip() for l in common.read_text(p).splitlines() if l.strip()] if p.exists() else []


def is_gl(src):
    """OPENSHC_PROBE_GL=1/0 forces it; otherwise a file in cmake/compiler-flags-gl.txt is probed under /GL."""
    force = os.environ.get('OPENSHC_PROBE_GL')
    if force in ('0', '1'):
        return force == '1'
    return _rel(src) in _lines('cmake/compiler-flags-gl.txt')


def _gl_obj(rel):
    return common.ROOT / common.BUILD_DIR / 'CMakeFiles' / 'OpenSHC.dll.dir' / (rel + '.obj')


def gl_callee_objects(src):
    """The /GL objects quick_gl.py links with: every `X_Func::name` the file calls, transitively, whose
    `.../X/name.cpp` is in the build list and in compiler-flags-gl.txt and already built."""
    gl = set(_lines('cmake/compiler-flags-gl.txt'))
    build = [f for f in _lines('cmake/openshc-sources.txt.local') if f in gl and _gl_obj(f).exists()]
    target = _rel(src)
    seen, todo = [], [target]
    while todo:
        f = todo.pop(0)
        if f in seen:
            continue
        seen.append(f)
        text = common.read_text(common.ROOT / f)
        for c, n in sorted(set(re.findall(r'(\w+)_Func::\s*(\w+)', text))):
            todo += [b for b in build if b.endswith('/%s/%s.cpp' % (c, n))]
    return [str(_gl_obj(f)) for f in seen if f != target]


def compile_command(src, tag='r'):
    """The command line to run under cdb so that c2 generates the code of `src`.

    Without /GL that is the compile itself. With /GL, c2 only runs at link time, inside link.exe /LTCG, so the
    file is first compiled with /GL here (no debugger needed) and the returned command is the LTCG link of that
    object with its callees' /GL objects, as in quick_gl.py: the code c2 generates there is the code the build
    produces, inlining and callee register knowledge included."""
    cc = json.loads(common.read_text(common.BUILD_DIR / 'compile_commands.json'))
    ours = [e for e in cc if 'OpenSHC.dll.dir' in e['command']
            and '/src/OpenSHC/' in e['file'].replace('\\', '/')]
    if not ours:
        sys.exit('configure the build first')
    o = str(out).replace('\\', '/')
    gl = is_gl(src)
    base = ([e for e in ours if (' /GL ' in e['command']) == gl] or ours)[0]
    cmd = re.sub(r'/Fo\S+', lambda _m: '/Fo%s/%s.obj' % (o, tag), base['command'])   # one .obj per run, so runs can overlap
    cmd = re.sub(r'-c \S+$', lambda _m: '-c ' + os.path.abspath(src), cmd)
    if not gl:
        # c2 only runs at compile time without /GL; with it, code generation moves to the link and no
        # breakpoint is ever reached. The first compile_commands entry may be a /GL file.
        return cmd.replace(' /GL ', ' '), base['directory']
    if ' /GL ' not in cmd:
        cmd = cmd.replace(' /c ', ' /GL /c ', 1) if ' /c ' in cmd else cmd.replace(' -c ', ' /GL -c ', 1)
    r = subprocess.run(cmd, cwd=base['directory'], env=_env(), capture_output=True, text=True, timeout=3600)
    if r.returncode:
        sys.exit('/GL compile failed:\n' + ('\n'.join(l for l in r.stdout.splitlines() if 'error' in l) or r.stdout[-1500:]))
    dll = '%s/%s.gl.dll' % (o, tag)
    link = ['"%s"' % (common.ROOT / 'MSVC1400-SP1' / 'VC' / 'bin' / 'link.exe'), '/nologo', '/LTCG', '/DLL',
            '/NOENTRY', '/FORCE:UNRESOLVED', '/OPT:NOREF', '/OPT:NOICF', '/NODEFAULTLIB', '/OUT:"%s"' % dll,
            '/PDB:"%s/%s.gl.pdb"' % (o, tag), '"%s/%s.obj"' % (o, tag)]
    link += ['"%s"' % p for p in gl_callee_objects(src)]
    return ' '.join(link), o


def _env():
    env = common.build_env()
    env['PATH'] = str(common.ROOT / 'MSVC1400-SP1' / 'Common7' / 'IDE') + os.pathsep + env['PATH']
    return env


def run(lines, src, tag):
    path = out / (tag + '.cdb')
    common.write_text(path, c2base.rebase('\r\n'.join(lines) + '\r\n'))
    cmd, cwd = compile_command(src, tag)
    full = '"%s" -cf "%s" %s' % (CDB, path, cmd)
    r = subprocess.run(full, cwd=cwd, env=_env(), capture_output=True, text=True, timeout=3600)
    common.write_text(out / (tag + '.log'), r.stdout)
    return r.stdout


NAME = ('.if (poi(@$t2) != 0) { .if (poi(poi(@$t2)+4) != 0) { da poi(poi(@$t2)+4)+1 L28 } .else { .printf '
        + EQ + '(temp)' + NL + EQ + ' } } .else { .printf ' + EQ + '(nosym)' + NL + EQ + ' }')


def dump_cmd(tag):
    # one line per colour record: REC <tag> idx size weight class align
    return ('r $t1=0; .while (@$t1 < poi(' + REC_COUNT + ')) { r $t2 = poi(' + REC_BASE + ') + @$t1*0n28; '
            '.printf ' + EQ + 'REC ' + tag + ' %d sz=%d wt=%d cls=%d al=%d' + NL + EQ +
            ', @$t1, poi(@$t2+8), poi(@$t2+0xc), (poi(@$t2+0x18) & 0xff), poi(@$t2+0x14); r $t1=@$t1+1 }')


def list_cmd():
    # the symStackElements list at ColorStackElements entry, head to tail: LIST idx elem size weight kind name
    return ('r $t2=poi(' + ELEM_HEAD + '); r $t1=0; .while (@$t2 != 0) { .printf ' + EQ +
            'LIST %d %x sz=%d wt=%d kind=%d ' + EQ + ', @$t1, @$t2, poi(@$t2+0x20), poi(@$t2+0x38), (poi(@$t2+4) & 0xff); '
            + NAME + '; r $t1=@$t1+1; r $t2=poi(@$t2+0x30) }')


def add_cmd():
    # every AddStackElement call: ADD elem size weight-before caller name
    return ('r $t2=@edx; .printf ' + EQ + 'ADD %x sz=%d wt=%d ret=%x tup=%x op=%x esi=%x edi=%x ' + EQ +
            ', @edx, poi(@edx+0x20), poi(@edx+0x38), poi(@esp), @ebx, poi(@ebx+4), @esi, @edi; ' + NAME)


ADD_RE = re.compile(r'^ADD ([0-9a-f]+) sz=(\d+) wt=(-?\d+) ret=([0-9a-f]+)(?: tup=([0-9a-f]+) op=([0-9a-f]+))?'
                    r'(?: esi=([0-9a-f]+) edi=([0-9a-f]+))? \s*(?:[0-9a-f]{8}\s+"([^"]*)"|\((temp|nosym)\))', re.M)
LIST_RE = re.compile(r'^LIST (\d+) ([0-9a-f]+) sz=(\d+) wt=(\d+) kind=(\d+) \s*(?:[0-9a-f]{8}\s+"([^"]*)"|\((temp|nosym)\))', re.M)


def parse(txt):
    """The ADD sequence and the final LIST of a probe log, as plain tuples."""
    adds = [(m.group(1), int(m.group(2)), int(m.group(3)), m.group(9) or m.group(10)) for m in ADD_RE.finditer(txt)]
    lst = [(m.group(2), int(m.group(3)), int(m.group(4)), m.group(6) or m.group(7)) for m in LIST_RE.finditer(txt)]
    return adds, lst, bool(re.search(r'^SORTED', txt, re.M))


def simulate(adds):
    """Replay AddStackElement (c2.dll 0x10be9190) over an ADD sequence of (elem, size, ...).

    First call for an element: insert it after every element whose size is <= its own, weight 1.
    Later calls: weight += 1, then move it forward past the same-size predecessors whose weight
    is strictly lower, stopping behind the first whose weight is >= the new one. Returns the
    list head-to-tail as [(elem, size, weight)]. test_slot_rules.py checks this against the
    recorded lists; slot_probe.py prints a mismatch if the live list ever disagrees.
    """
    order = []                        # elem ids head-to-tail
    size, weight = {}, {}
    for elem, sz in ((a[0], a[1]) for a in adds):
        if elem not in weight:
            size[elem], weight[elem] = sz, 1
            i = 0
            while i < len(order) and size[order[i]] <= sz:
                i += 1
            order.insert(i, elem)
            continue
        weight[elem] += 1
        i = order.index(elem)
        j = i
        while j > 0 and size[order[j - 1]] == sz and weight[order[j - 1]] < weight[elem]:
            j -= 1
        if j != i:
            order.pop(i)
            order.insert(j, elem)
    return [(e, size[e], weight[e]) for e in order]


def regime(frame, gs_buffer):
    """Does ColorStackElements sort the colours? Only for a frame over 0x80 bytes or a /GS
    buffer (Function+0xAC & 1); otherwise the element list order IS the slot order."""
    return 'sorted' if (frame > 0x80 or gs_buffer) else 'list-order'


def name_test(name):
    """cdb commands that leave $t6 == 1 iff the mangled name at $t7 starts with "?NAME@":
    every full dword of the prefix compared exactly, the tail dword under a mask, multiplied
    into $t6 one comparison per command. Comparing only the first 8 bytes picked
    UpdateUnitLossSpeechFeedback_RelativeValueForGenie for UpdateUnitLossSpeechFeedback."""
    import struct
    prefix = ('?' + name + '@').encode('ascii')
    terms = []
    full = len(prefix) // 4
    for i in range(full):
        (w,) = struct.unpack('<I', prefix[4 * i:4 * i + 4])
        terms.append('(poi(@$t7+0x%x)==0x%x)' % (4 * i, w))     # cdb's default radix is 16: +12 would mean +0x12
    rest = len(prefix) - 4 * full
    if rest:
        (w,) = struct.unpack('<I', prefix[4 * full:] + chr(0).encode() * (4 - rest))
        mask = (1 << (8 * rest)) - 1
        terms.append('((poi(@$t7+0x%x)&0x%x)==0x%x)' % (4 * full, mask, w))
    # one comparison per `r` command, multiplied into the flag (MASM has no logical not)
    cmds = ['r $t6=1']
    for t in terms:
        cmds.append('r $t6=@$t6*' + t)
    return '; '.join(cmds)


def gate_for(name):
    """bp0 command that enables bps 1-4 only for the function whose mangled name is
    "?NAME@...": GlobalRegAlloc invocation numbers drift between runs (function order depends on
    pointer values), so a --invocation N probe can land on a neighbour; the name cannot."""
    return ('r $t7=poi(poi(@eax)+4); ' + name_test(name) + '; .if (@$t6 != 0) { .printf ' + EQ +
            'FOUND' + NL + EQ + '; be 1-4 } .else { bd 1-4 }; gc')


def probe(src, invocation, name=None):
    lines = ['sxe ld:c2', 'g',
             'bp1 ' + ADD_STACK_ELEMENT + ' "' + add_cmd() + '; gc"',
             'bp2 ' + COLOR_ENTRY + ' "' + list_cmd() + '; gc"',
             'bp3 ' + BEFORE_SORT + ' ".printf ' + EQ + 'SORTED' + NL + EQ + '; gc"',
             'bp4 ' + AFTER_SORT + ' "' + dump_cmd('OUT') + '; gc"',
             'bd 1-4', 'r $t0=0',
             ('bp0 ' + GLOBAL_REG_ALLOC + ' "' + gate_for(name) + '"') if name else
             ('bp0 ' + GLOBAL_REG_ALLOC + ' "r $t0=@$t0+1; .if (@$t0==0n' + str(invocation) +
              ') { be 1-4 }; .if (@$t0==0n' + str(invocation + 1) + ') { bd 1-4 }; gc"'),
             'g', 'q', '']
    txt = run(lines, src, 'slots-%s-%s' % (os.path.basename(src)[:-4], name or invocation))
    if 'Malformed' in txt or 'Syntax error' in txt:
        sys.exit('cdb rejected a command - see ' + str(out))
    return txt


def find(src, name):
    """Which GlobalRegAlloc invocation(s) build a frame holding local NAME: the element list is
    dumped at ColorStackElements for every invocation, tagged with the invocation count."""
    lines = ['sxe ld:c2', 'g', 'r $t0=0',
             'bp0 ' + GLOBAL_REG_ALLOC + ' "r $t0=@$t0+1; gc"',
             'bp2 ' + COLOR_ENTRY + ' ".printf ' + EQ + 'INV %d' + NL + EQ + ', @$t0; ' + list_cmd() + '; gc"',
             'g', 'q', '']
    txt = run(lines, src, 'find-%s' % os.path.basename(src)[:-4])
    hits = []
    for block in re.split(r'^INV ', txt, flags=re.M)[1:]:
        inv = int(block.split(chr(10), 1)[0])
        names = re.findall(r'^LIST \d+ [0-9a-f]+ sz=\d+ wt=\d+ kind=\d+ \s*[0-9a-f]{8}\s+"([^"]*)"', block, re.M)
        if name in names:
            hits.append((inv, names))
    return hits


if __name__ == '__main__':
    argv = [a for a in sys.argv[1:] if not a.startswith('--')]
    inv = None
    for i, a in enumerate(sys.argv):
        if a == '--invocation' and i + 1 < len(sys.argv):
            inv = int(sys.argv[i + 1]); argv = [x for x in argv if x != sys.argv[i + 1]]
        elif a.startswith('--invocation='):
            inv = int(a.split('=', 1)[1])
    want = None
    for i, a in enumerate(sys.argv):
        if a == '--find' and i + 1 < len(sys.argv):
            want = sys.argv[i + 1]; argv = [x for x in argv if x != want]
    if argv and want:
        for inv, names in find(argv[0], want):
            print('invocation %d: %s' % (inv, ' '.join(names)))
        sys.exit(0)
    name = None
    for i, a in enumerate(sys.argv):
        if a == '--name' and i + 1 < len(sys.argv):
            name = sys.argv[i + 1]; argv = [x for x in argv if x != name]
    if not argv or (inv is None and name is None):
        sys.exit(__doc__)
    txt = probe(argv[0], inv, name)
    name_re = r'(?:[0-9a-f]{8}\s+"([^"]*)"|\((temp|nosym)\))'
    print('### AddStackElement calls (walk order)')
    for m in re.finditer(r'^ADD ([0-9a-f]+) sz=(\d+) wt=(-?\d+) ret=([0-9a-f]+) tup=([0-9a-f]+) op=([0-9a-f]+) esi=([0-9a-f]+) edi=([0-9a-f]+) \s*' + name_re, txt, re.M):
        print('  %8s sz=%-3s wt=%-3s ret=%s tup=%8s op=%4s node=%8s outer=%8s  %s' % (m.group(1), m.group(2), m.group(3), m.group(4), m.group(5), m.group(6), m.group(7), m.group(8), m.group(9) or m.group(10)))
    print('### symStackElements at ColorStackElements entry (head to tail)')
    for m in re.finditer(r'^LIST (\d+) ([0-9a-f]+) sz=(\d+) wt=(\d+) kind=(\d+) \s*' + name_re, txt, re.M):
        print('  %3s %8s sz=%-3s wt=%-3s kind=%s  %s' % (m.group(1), m.group(2), m.group(3), m.group(4), m.group(5), m.group(6) or m.group(7)))
    adds, lst, sorted_ = parse(txt)
    predicted = [e for e, _s, _w in simulate(adds)]
    if predicted == [e for e, _s, _w, _n in lst]:
        print('### simulate() reproduces the recorded list (%d elements)' % len(lst))
    else:
        print('### simulate() DISAGREES with the recorded list - the rule in slot_probe.py is incomplete here')
    print('### QSortColors ran: %s' % ('yes' if sorted_ else 'NO (frame <= 0x80, no /GS buffer)'))
    print('### colour records after the (optional) sort')
    for m in re.finditer(r'^REC OUT (\d+) sz=(\d+) wt=(\d+) cls=(\d+) al=(\d+)', txt, re.M):
        print('  %3s sz=%-3s wt=%-3s cls=%s al=%s' % m.groups())
