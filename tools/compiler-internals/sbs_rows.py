# sbs_rows.py FILE.sbs [A B] : rows of a quick_diff --sbs dump that differ after registers are anonymised
# (row number, both sides, source line); the count goes to stderr. Use it on `unitqd.py ... --sbs -s` output.
import re, sys
R = re.compile(r'\b(e?[abcd]x|e?[sd]i|e?[sb]p|[abcd][lh])\b')
def norm(s):
    s = s.replace('dword ptr [G]+G', 'dword ptr [G]').replace(']+G', ']')
    return R.sub('R', s).strip()
rows = open(sys.argv[1], encoding='utf-8', errors='replace').read().split('\n')[1:]
a = int(sys.argv[2]) if len(sys.argv) > 2 else 0
b = int(sys.argv[3]) if len(sys.argv) > 3 else 10**9
n = 0
for i, l in enumerate(rows, 1):
    if len(l) < 47: continue
    left, mark, right = l[:45], l[45:47], l[47:]
    m = re.match(r'(.*?)\s+(\d+)?\s*$', right)
    r, src = (m.group(1), m.group(2) or '') if m else (right, '')
    if norm(left) != norm(r) and a <= i <= b:
        print('%5d  %-42s | %-42s %s' % (i, left.strip()[:42], r.strip()[:42], src)); n += 1
print('rows differing:', n, file=sys.stderr)
