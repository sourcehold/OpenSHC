"""shift_sweep.py, compiled where the function really lives.

shift_sweep.py compiles a padded copy beside the original, under another file name, and on its own. Since #596 a
function in a function-visibility span is compiled inside its unit wrapper
(build-RelWithDebInfo/function-visibility-units/unit_NNN.cpp), and every earlier member's headers count towards its
symbol numbers. A copy under another name also gave different code from the real file in at least one case. This
tool pads the function's real translation unit (the standalone .cpp, or its unit wrapper) at its own path with N
`typedef short __shiftpadK;` lines, compiles it with its own DLL command, and scores every listed function of that
translation unit from the one listing (quick_diff ratio). The file is backed up as FILE.sweepbak and restored.

usage: real_shift_sweep.py OUT.jsonl LIST.txt [--shifts 0-63] [-j 12] [--nopdb] [--reverse]
                                                                         LIST lines: `name path` (path from the root)
       real_shift_sweep.py OUT.jsonl --unit FILE [--before] [--shifts ...]  every function of FILE's translation unit
       real_shift_sweep.py OUT.jsonl --report                               functions whose ratio varies

--unit FILE (a .cpp, path from the root) measures every marked function of the translation unit that compiles FILE:
all members of its wrapper, or FILE alone. --before puts the padding where cmake/unit-padding.txt puts it, right
before the wrapper includes FILE (so only FILE and the members after it move), in the generator's own form, after the
N the manifest already gives FILE: shift S then means the manifest line `FILE N+S`. FILE needs a wrapper, so give a
.cpp in no group the line `FILE 0` and configure first. Choose a shift at which no function of the unit is lower than
at shift 0, then confirm it with a full build and reccmp: only the build counts.

OUT.jsonl is appended to and resumable per (translation unit, shift). Run from anywhere; never while a build runs.
--nopdb compiles without /Zi and the PCH: the jobs then run in parallel instead of queueing on mspdbsrv, the code is
the same, and the symbol numbers move by a constant, so its shift N is some other real shift. Use it with all 64
shifts to ask whether any shift reaches 1.0; its "now" column is not the build's figure.
Standalone files run first, unit wrappers after them, so a standalone file that a wrapper includes as a header
function is never padded while that wrapper compiles. A large wrapper takes minutes per compile; give it a short
--shifts screen. If the run is killed, put each FILE.sweepbak back over FILE.

A function at 1.0 only for some shifts has the right source: its status can carry the best figure ("100.0 at best
TU symbol count"), as matching-tricks.md (14) describes. To make the build reach it, give the shift to
cmake/unit-padding.txt (--before above); never write the padding into a source file.
"""

import json
import os
import re
import shutil
import subprocess
import sys
import threading
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')).replace('\\', '/')
UNITS = ROOT + '/build-RelWithDebInfo/function-visibility-units'
MARK = r'FUNCTION: STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)[^\n]*\n[^\n(]*?(?:(\w+)::)?(\w+)\('
PADDING = ROOT + '/cmake/unit-padding.txt'


def generator():
    """cmake/function-visibility-units.py, for pad_lines and the padding manifest's syntax."""
    import importlib.util
    spec = importlib.util.spec_from_file_location('fvu', ROOT + '/cmake/function-visibility-units.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def arg(flag, default=None):
    return sys.argv[sys.argv.index(flag) + 1] if flag in sys.argv else default


def spans(xs):
    out, start = [], None
    for i, x in enumerate(xs):
        if start is None:
            start = x
        if i + 1 == len(xs) or xs[i + 1] != x + 1:
            out.append(str(start) if start == x else '%d-%d' % (start, x))
            start = None
    return ','.join(out)


def report(out_path):
    runs, codes = {}, {}
    for line in open(out_path, encoding='utf-8'):
        r = json.loads(line)
        runs.setdefault((r['tu'], r['name'], r.get('before')), {})[r['shift']] = r['ratio']
        codes.setdefault((r['tu'], r['name'], r.get('before')), {})[r['shift']] = r.get('code')
    rows = []
    for k, by in runs.items():
        vals = set(v for v in by.values() if v is not None)
        if len(vals) > 1 or len(set(codes[k].values())) > 1:
            best = max(vals)
            rows.append((k[1], by.get(0), best, [s for s in sorted(by) if by[s] == best], len(by), codes[k]))
    print('%d functions measured, %d vary with the symbol count' % (len(runs), len(rows)))
    for name, now, best, good, total, code in sorted(rows, key=lambda r: (r[1] or 0) - r[2]):
        print('%-60s now %s  best %.4f at %d/%d  %s' % (
            name, '%.4f' % now if now is not None else '  -   ', best, len(good), total, spans(good)))
        # the ratio reads every global as G, so a swap of two loads from different globals does not move it: the
        # listing's own text tells those apart, and only reccmp can say which of them is the original's
        classes = {}
        for n in good:
            classes.setdefault(code.get(n), []).append(n)
        if len(classes) > 1:
            print('%60s code at best: %s' % ('', '  '.join(
                '%s%s: %s' % (c, ' (now)' if 0 in g else '', spans(g)) for c, g in classes.items())))


def listing_hash(asm, cls, name):
    """A short hash of the function's listing with the global names kept (the ratio reads them all as G), and the
    labels, local name numbers and line comments left out."""
    import hashlib
    txt = open(asm, errors='replace').read()
    m = re.search(r'^(\?%s@%s@\S+) PROC.*?\n(.*?)^\1 ENDP' % (name, cls), txt, re.S | re.M)
    if not m:
        return None
    body = '\n'.join(l.split(';')[0].rstrip() for l in m.group(2).splitlines())
    # labels and block-scope locals carry symbol numbers in their names (`$LN63@f`, `_slider$119874`)
    body = re.sub(r'\$\d+\b', '$', re.sub(r'\$LN\d+@\w+', 'L', body))
    return hashlib.sha1(body.encode()).hexdigest()[:6]


def worker():
    """One translation unit, every shift; the spec comes as JSON on stdin, one JSON line out per function and shift."""
    import difflib
    spec = json.load(sys.stdin)
    sys.argv = ['quick_diff.py']
    sys.path.insert(0, ROOT + '/tools/reimplementation-helper/batch')
    import quick_diff as qd
    real_run = subprocess.run
    tu = spec['tu']
    cmd = spec['cmd']
    if spec.get('nopdb'):
        # every /Zi compile writes the one vc80.pdb through mspdbsrv, which serialises the jobs; without /Zi and the
        # PCH the code is the same and only the symbol numbers move by a constant (a rotation of the 64 shifts)
        cmd = ' '.join(t for t in cmd.split() if not (t == '/Zi' or t.startswith(('/Yu', '/Fp', '/Fd'))))
    qd.base = {'command': cmd, 'directory': spec['dir']}
    orig = {name: [qd.canon(x) for x in qd.orig(va)] for name, va, cls in spec['funcs']}
    text = open(tu, encoding='utf-8', newline='').read()
    before = spec.get('before')
    if before:
        at = text.lower().index(('#include "%s/%s"' % (ROOT, before['file'])).lower())
        pad_lines = generator().pad_lines
    if os.path.exists(tu + '.sweepbak'):
        # another sweep pads this translation unit now (or a killed one left its backup): two at once back up each
        # other's padding and leave it in the file
        sys.exit('%s.sweepbak exists: another sweep runs on this translation unit, or put it back over the file' % tu)
    shutil.copyfile(tu, tu + '.sweepbak')
    try:
        for n in spec['shifts']:
            if before:
                padded = text[:at] + pad_lines(before['file'], n, before['first']) + text[at:]
            else:
                padded = ''.join('typedef short __shiftpad%d;\n' % k for k in range(n)) + text
            open(tu, 'w', encoding='utf-8', newline='').write(padded)
            for i, (name, va, cls) in enumerate(spec['funcs']):
                b = qd.ours(tu, cls, name)
                # the other functions of this translation unit come from the same listing: skip the recompile
                subprocess.run = lambda *a, **k: subprocess.CompletedProcess(a, 0, '', '')
                ratio = code = None
                if b is not None:
                    b = [qd.canon(x) for x in b]
                    ratio = round(difflib.SequenceMatcher(None, orig[name], b, autojunk=False).ratio(), 4)
                    code = listing_hash(qd.out + '/x.asm', cls, name)
                print(json.dumps({'tu': tu, 'name': name, 'shift': n, 'ratio': ratio, 'code': code,
                                  'nopdb': bool(spec.get('nopdb')), 'before': before['file'] if before else None}),
                      flush=True)
            subprocess.run = real_run
    finally:
        shutil.copyfile(tu + '.sweepbak', tu)
        os.remove(tu + '.sweepbak')


def scope(path, name):
    src = open(ROOT + '/' + path, encoding='utf-8').read()
    m = next(m for m in re.finditer(MARK, src) if m.group(3) == name)
    cls = m.group(2)
    if cls is None:
        scopes = re.findall(r'^\s*namespace\s+(\w+)\s*\{', src[:m.start()], re.M)
        cls = scopes[-1] if scopes else r'\w+'
    return int(m.group(1), 16), cls


def main():
    out_path = os.path.abspath(sys.argv[1])
    if '--report' in sys.argv:
        report(out_path)
        return
    shifts = []
    for part in arg('--shifts', '0-63').split(','):
        a, _, b = part.partition('-')
        shifts += range(int(a), int(b) + 1) if b else [int(a)]
    jobs = int(arg('-j', '12'))

    member_of = {}
    # the wrappers of this configuration: a wrapper number the generator no longer uses keeps its old file
    for w in re.findall(r'"([^"]*/unit_\d+\.cpp)"', open(UNITS + '/units.cmake', encoding='utf-8').read()):
        members = open(w, encoding='utf-8').read().split('// Members:')[-1]
        for m in re.findall(r'#include "(.*?\.cpp)"', members):
            member_of[m.replace(ROOT + '/', '')] = w.replace('\\', '/')
    commands = {}
    for e in json.load(open(ROOT + '/build-RelWithDebInfo/compile_commands.json')):
        if 'OpenSHC.exe.dir' in e['command']:
            commands[e['file'].replace('\\', '/')] = e

    tus = {}
    unit = arg('--unit')
    before = None
    if unit:
        unit = unit.replace('\\', '/')
        tu = member_of.get(unit, ROOT + '/' + unit)
        paths = [m for m, w in member_of.items() if w == tu] if tu.startswith(UNITS) else [unit]
        for path in paths:
            for m in re.finditer(MARK, open(ROOT + '/' + path, encoding='utf-8').read()):
                if (m.group(3), path) not in [(n, q) for n, q in tus.get(tu, [])]:
                    tus.setdefault(tu, []).append((m.group(3), path))
        tus[tu] = [(name,) + scope(path, name) for name, path in tus[tu]]
        if '--before' in sys.argv:
            if not tu.startswith(UNITS):
                sys.exit('%s has no wrapper: give it the line `%s 0` in cmake/unit-padding.txt and configure' % (unit, unit))
            first = dict(generator().parse_padding_manifest(PADDING)).get(unit, 0)
            before = {'file': unit, 'first': first}
    else:
        for line in open(sys.argv[2], encoding='utf-8'):
            p = line.split()
            if len(p) >= 2:
                name, path = p[0], p[1]
                tus.setdefault(member_of.get(path, ROOT + '/' + path), []).append((name,) + scope(path, name))

    done = set()
    if os.path.exists(out_path):
        for line in open(out_path, encoding='utf-8'):
            r = json.loads(line)
            if r.get('before') == (before['file'] if before else None):
                done.add((r['tu'], r['shift']))
    lock = threading.Lock()

    def run(tu):
        todo = [s for s in shifts if (tu, s) not in done]
        if not todo:
            return
        e = commands[tu]
        spec = json.dumps({'tu': tu, 'cmd': e['command'], 'dir': e['directory'], 'funcs': tus[tu], 'shifts': todo,
                           'nopdb': '--nopdb' in sys.argv, 'before': before})
        env = dict(os.environ, QD_OUT='rss_' + re.sub(r'\W', '_', os.path.basename(tu)))
        r = subprocess.run([sys.executable, os.path.abspath(__file__), '--worker'], input=spec, capture_output=True,
                           text=True, env=env, cwd=ROOT)
        with lock:
            with open(out_path, 'a', encoding='utf-8') as f:
                f.writelines(l + '\n' for l in r.stdout.splitlines() if l.startswith('{'))
            print('%s %s' % ('FAIL' if r.returncode else 'done', os.path.basename(tu)), flush=True)
            if r.returncode:
                print(r.stderr[-800:], flush=True)

    alone = [t for t in tus if not t.startswith(UNITS)]
    if '--reverse' in sys.argv:
        alone.reverse()
    for group in (alone, [t for t in tus if t.startswith(UNITS)]):
        with ThreadPoolExecutor(jobs) as ex:
            list(ex.map(run, group))


if __name__ == '__main__':
    if '--worker' in sys.argv:
        worker()
    else:
        main()
