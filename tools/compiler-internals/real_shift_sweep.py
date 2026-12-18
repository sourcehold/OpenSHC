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
       real_shift_sweep.py OUT.jsonl --report                               functions whose ratio varies

OUT.jsonl is appended to and resumable per (translation unit, shift). Run from anywhere; never while a build runs.
--nopdb compiles without /Zi and the PCH: the jobs then run in parallel instead of queueing on mspdbsrv, the code is
the same, and the symbol numbers move by a constant, so its shift N is some other real shift. Use it with all 64
shifts to ask whether any shift reaches 1.0; its "now" column is not the build's figure.
Standalone files run first, unit wrappers after them, so a standalone file that a wrapper includes as a header
function is never padded while that wrapper compiles. A large wrapper takes minutes per compile; give it a short
--shifts screen. If the run is killed, put each FILE.sweepbak back over FILE.

A function at 1.0 only for some shifts has the right source: its status can carry the best figure ("100.0 at best
TU symbol count"), as matching-tricks.md (14) describes. Do not pad a translation unit to get there.
"""

import glob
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
    runs = {}
    for line in open(out_path, encoding='utf-8'):
        r = json.loads(line)
        runs.setdefault((r['tu'], r['name']), {})[r['shift']] = r['ratio']
    rows = []
    for (tu, name), by in runs.items():
        vals = set(v for v in by.values() if v is not None)
        if len(vals) > 1:
            best = max(vals)
            rows.append((name, by.get(0), best, [s for s in sorted(by) if by[s] == best], len(by)))
    print('%d functions measured, %d vary with the symbol count' % (len(runs), len(rows)))
    for name, now, best, good, total in sorted(rows, key=lambda r: (r[1] or 0) - r[2]):
        print('%-60s now %s  best %.4f at %d/%d  %s' % (
            name, '%.4f' % now if now is not None else '  -   ', best, len(good), total, spans(good)))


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
    shutil.copyfile(tu, tu + '.sweepbak')
    try:
        for n in spec['shifts']:
            pad = ''.join('typedef short __shiftpad%d;\n' % k for k in range(n))
            open(tu, 'w', encoding='utf-8', newline='').write(pad + text)
            for i, (name, va, cls) in enumerate(spec['funcs']):
                b = qd.ours(tu, cls, name)
                # the other functions of this translation unit come from the same listing: skip the recompile
                subprocess.run = lambda *a, **k: subprocess.CompletedProcess(a, 0, '', '')
                ratio = None
                if b is not None:
                    b = [qd.canon(x) for x in b]
                    ratio = round(difflib.SequenceMatcher(None, orig[name], b, autojunk=False).ratio(), 4)
                print(json.dumps({'tu': tu, 'name': name, 'shift': n, 'ratio': ratio, 'nopdb': bool(spec.get('nopdb'))}),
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
    for w in sorted(glob.glob(UNITS + '/unit_*.cpp')):
        members = open(w, encoding='utf-8').read().split('// Members:')[-1]
        for m in re.findall(r'#include "(.*?\.cpp)"', members):
            member_of[m.replace(ROOT + '/', '')] = w.replace('\\', '/')
    commands = {}
    for e in json.load(open(ROOT + '/build-RelWithDebInfo/compile_commands.json')):
        if 'OpenSHC.exe.dir' in e['command']:
            commands[e['file'].replace('\\', '/')] = e

    tus = {}
    for line in open(sys.argv[2], encoding='utf-8'):
        p = line.split()
        if len(p) >= 2:
            name, path = p[0], p[1]
            tus.setdefault(member_of.get(path, ROOT + '/' + path), []).append((name,) + scope(path, name))

    done = set()
    if os.path.exists(out_path):
        for line in open(out_path, encoding='utf-8'):
            r = json.loads(line)
            done.add((r['tu'], r['shift']))
    lock = threading.Lock()

    def run(tu):
        todo = [s for s in shifts if (tu, s) not in done]
        if not todo:
            return
        e = commands[tu]
        spec = json.dumps({'tu': tu, 'cmd': e['command'], 'dir': e['directory'], 'funcs': tus[tu], 'shifts': todo,
                           'nopdb': '--nopdb' in sys.argv})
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
