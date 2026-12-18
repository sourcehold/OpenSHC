"""Normalise a cl /FAs listing for the data probes: one line per instruction, every data symbol (a memory operand
or an OFFSET) replaced by G, so two listings compare by code only.

    python norm.py LISTING.asm
"""
import re
import sys

SYMBOL = re.compile(r'(PTR |OFFSET )(\?[\w@?$]+|_[A-Za-z]\w*)')
out = []
on = False
for l in open(sys.argv[1], errors='replace'):
    if re.match(r'^\S+\s+PROC', l):
        on = True
        name = l.split()[0]
        out.append('INIT' if name.startswith('??__E') else name)
        continue
    if re.match(r'^\S+\s+ENDP', l):
        on = False
        continue
    if on and l.startswith('\t') and l.strip() and not l.strip().startswith(';'):
        s = l.split(';')[0].strip()
        s = SYMBOL.sub(lambda m: m.group(1) + 'G', s)
        s = re.sub(r'\$L\w+|\$LN\w+', 'L', s)
        out.append('  ' + s)
print('\n'.join(out))
