"""Compare every branch target and every jump table of one function with the original's.

usage: branch_targets.py X.ASM FUNCSUBSTR ORIG.DIS CODE_END TABLES_END

`quick_diff.py --targets` folds labels and cannot tell two copies of an identical block apart (exit blocks:
`pop; pop; ret`), so a branch that lands in another copy than the original's passes the unit diff and costs
lines in reccmp. This compares, branch by branch, the instruction index of the target, and the entries of the
jump tables, skipping alignment padding.

X.ASM       the /FA listing of the last unit quick diff (build-RelWithDebInfo/batch/uqd_<tag>/x.asm)
FUNCSUBSTR  a part of the function's decorated name that selects its PROC
ORIG.DIS    the original's disassembly with addresses, one instruction per line (`<address>  <instruction>`)
CODE_END    hex address of the first byte behind the function's code
TABLES_END  hex address of the first byte behind its jump tables (= CODE_END when it has none)
"""
import re, struct, sys

asm, func, dis, code_end, tab_end = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4], 16), int(sys.argv[5], 16)

# ours
lines = open(asm, encoding='utf-8', errors='replace').read().split('\n')
start = next(i for i, l in enumerate(lines) if func in l and ' PROC' in l)
end = next(i for i, l in enumerate(lines) if func in l and ' ENDP' in l)
ins, label, tables, pend = [], {}, [], []
for l in lines[start + 1:end]:
    l = l.split(';')[0].rstrip()
    if not l.strip():
        continue
    m = re.match(r'^(\$\w+@\w+):', l)
    if m:
        pend.append(m.group(1))
        continue
    t = l.strip()
    if t.startswith('DD'):
        if pend:
            tables.append([])
            pend = []
        tables[-1].append(t.split()[1])
        continue
    if t.startswith(('npad', 'ALIGN', 'align')):
        continue
    for p in pend:
        label[p] = len(ins)
    pend = []
    ins.append(t)
ours = []
for t in ins:
    p = t.split()
    if p[0].startswith('j') and p[-1].startswith('$') and '[' not in p[-1]:
        ours.append((p[0], label[p[-1]]))
    else:
        ours.append((p[0], None))
ours_tab = [[label[x] for x in t] for t in tables]

# original
o, at = [], {}
for l in open(dis):
    a = int(l[:8], 16)
    if a >= code_end:
        break
    t = l[10:].strip()
    mn = t.split()[0]
    if mn in ('nop', 'int3') or t == 'mov edi, edi' or (mn == 'lea' and t.split()[1].rstrip(',') == t.split()[2].strip('[]') and len(t.split()) == 3):
        continue
    if o and o[-1][1] == 'jmp 0x%x' % a and a - o[-1][0] > 2:
        del at[o[-1][0]]
        o.pop()   # jmp over alignment padding
    at[a] = len(o)
    o.append((a, t))
orig = []
for a, t in o:
    p = t.split()
    if p[0].startswith('j') and re.match(r'^0x[0-9a-f]+$', p[-1]):
        orig.append((p[0], at.get(int(p[-1], 16), -1)))
    else:
        orig.append((p[0], None))
f = open('_original/Stronghold Crusader.exe', 'rb').read()
pe = struct.unpack_from('<I', f, 0x3c)[0]
nsec = struct.unpack_from('<H', f, pe + 6)[0]
opt = struct.unpack_from('<H', f, pe + 20)[0]
base = struct.unpack_from('<I', f, pe + 24 + 28)[0]
def rd(a, n):
    for s in range(nsec):
        q = pe + 24 + opt + 40 * s
        vsize, va, rsize, raw = struct.unpack_from('<IIII', f, q + 8)
        if va <= a - base < va + max(vsize, rsize):
            return f[raw + a - base - va: raw + a - base - va + n]
tstart = (code_end + 3) & ~3
while rd(tstart, 4) and struct.unpack('<I', rd(tstart, 4))[0] not in at:
    tstart += 4
orig_tab = [at.get(struct.unpack('<I', rd(a, 4))[0], -1) for a in range(tstart, tab_end, 4)]

print('instructions orig %d ours %d' % (len(orig), len(ours)))
bad = 0
for i in range(min(len(orig), len(ours))):
    if orig[i] != ours[i]:
        bad += 1
        print('  %4d  orig %-6s -> %s   ours %-6s -> %s   (%08x %s | %s)' % (
            i, orig[i][0], orig[i][1], ours[i][0], ours[i][1], o[i][0], o[i][1], ins[i]))
print('branches: %d  differing rows: %d' % (sum(1 for x in orig if x[1] is not None), bad))
flat = [x for t in ours_tab for x in t]
print('jump table entries orig %d ours %d  equal: %s' % (len(orig_tab), len(flat), orig_tab == flat))
if orig_tab != flat:
    print(orig_tab)
    print(flat)
