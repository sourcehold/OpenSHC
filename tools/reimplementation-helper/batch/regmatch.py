"""regmatch.py: for every game function reccmp scores below 100, what is left once registers are ignored.

Per function: reccmp raw, lines differing with registers folded (reg), with registers and stack offsets folded
(reg+slot), and whether what then remains is only instruction order (same multiset on both sides)."""
import collections, difflib, json, re, sys
sys.path.insert(0, 'tools/reimplementation-helper/batch')
import block_order as bo, common
def canon_reg(text):
    s = common.instruction(text)
    m = bo.JUMP.match(s)
    if m: return m.group(1) + ' L'
    s = re.sub(r'<OFFSET\d+>', '<T>', s)
    s = bo.REG.sub('r', s)
    return re.sub(r'\br:\w+', 'r', s)
def sides(entry, canon):
    o, u = [], []
    for hunk in entry.get('diff') or []:
        for block in hunk[1]:
            for kind, rows in block.items():
                for row in rows:
                    if kind != 'recomp': o.append(canon(row[1]))
                    if kind != 'orig': u.append(canon(row[1]))
    return o, u
def resid(o, u):
    ops = difflib.SequenceMatcher(None, o, u, autojunk=False).get_opcodes()
    n = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in ops if t != 'equal')
    a = collections.Counter(); b = collections.Counter()
    for t, i1, i2, j1, j2 in ops:
        if t != 'equal': a.update(o[i1:i2]); b.update(u[j1:j2])
    return n, a == b
rows = []
for e in json.load(open('reccmp/exe/diff.json'))['data']:
    if not e.get('name', '').startswith('OpenSHC') or e.get('matching', 0) >= 0.99995 or not e.get('diff'): continue
    r1, _ = resid(*sides(e, canon_reg)); r2, order = resid(*sides(e, bo.canon))
    rows.append((r2, r1, e['matching'] * 100, e['address'], e['name'].split('::')[-1], order))
rows.sort()
print('%d functions below 100' % len(rows))
print('reg+slot  reg   raw   address   name')
for r2, r1, raw, a, n, order in rows:
    print('%6d %5d %6.1f  %s %s%s' % (r2, r1, raw, a, n[:60], '   (order only)' if order and r2 else ''))
