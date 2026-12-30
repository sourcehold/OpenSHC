"""order_climb.py SRC BASEVARIANT FIRSTLINE N OUTDIR : hill-climb over orders of N consecutive lines (one statement per line)
starting at the 1-based FIRSTLINE of BASEVARIANT, scored by differing rows (sbs_rows.py over unitqd.py --sbs -s).
Run from the worktree root with OPENSHC_SOURCES_LIST set. Moves: every
swap of two lines and every move of one line. Lines that do not compile are skipped. Prints each improvement."""
import subprocess, sys, os, re, itertools
src, base, first, n, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
HERE = os.path.dirname(os.path.abspath(__file__))
PY = os.path.abspath('reccmp/exe/.venv/Scripts/python.exe')
os.makedirs(out, exist_ok=True)
L = open(base, encoding='utf-8').read().split('\n')
block = L[first - 1:first - 1 + n]
cache = {}
def score(order):
    key = tuple(order)
    if key in cache:
        return cache[key]
    M = L[:first - 1] + [block[i] for i in order] + L[first - 1 + n:]
    p = os.path.join(out, 'v_' + ''.join('%x' % i for i in order) + '.cpp')
    open(p, 'w', encoding='utf-8', newline='\n').write('\n'.join(M))
    sbs = p[:-4] + '.sbs'
    with open(sbs, 'w') as f:
        subprocess.run([PY, os.path.join(HERE, 'unitqd.py'), src, p, '--sbs', '-s'], stdout=f, stderr=subprocess.STDOUT)
    t = open(sbs, encoding='utf-8', errors='replace').read()
    if 'error C' in t or 'ratio' not in t:
        r = 10 ** 6
    else:
        o = subprocess.run(['python', os.path.join(HERE, 'sbs_rows.py'), sbs], capture_output=True, text=True)
        m = re.search(r'rows differing: (\d+)', o.stdout + o.stderr)
        r = int(m.group(1)) if m else 10 ** 6
    cache[key] = r
    return r
cur = list(range(n)); best = score(cur)
print('start', best, flush=True)
improved = True
while improved and best > 0:
    improved = False
    cands = []
    for a, b in itertools.combinations(range(n), 2):
        o = cur[:]; o[a], o[b] = o[b], o[a]; cands.append(o)
    for a in range(n):
        for b in range(n):
            if a != b:
                o = cur[:]; x = o.pop(a); o.insert(b, x); cands.append(o)
    for o in cands:
        s = score(o)
        if s < best:
            best, cur, improved = s, o, True
            print('better', best, ''.join('%x' % i for i in cur), flush=True)
            break
print('final', best, ''.join('%x' % i for i in cur), os.path.join(out, 'v_' + ''.join('%x' % i for i in cur) + '.cpp'), flush=True)
