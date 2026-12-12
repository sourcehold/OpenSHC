"""Check the compiler-generated global initializers and atexit destructors (SYNTHETIC markers) in the last reccmp run.

reccmp_report.py only covers functions with a FUNCTION marker. The functions convert_global_ctors.py hands to the
compiler are marked SYNTHETIC instead, and many of them read below 100% although they are right: reccmp counts a
line as different when both sides hold the same instruction but name its operand differently, e.g. the original's
unnamed atexit at 0x0057FA62 against our `atexit`, or a global whose resolver is off. This compares each differing
line by instruction and operand shape only, and reports the functions where the instructions themselves differ.

usage:
    check_generated_functions.py [NAME-SUBSTRING]
"""

import re
import sys

import common

REGISTER_OR_MEMORY = re.compile(r'\s*(e?[abcd]x|e?[sd]i|e?[bs]p|[abcd][lh]|(byte |word |dword )?(ptr )?\[X\])\s*')


def shape(line):
    """The instruction with every name, address and number reduced to one token."""
    s = re.sub(r'<OFFSET\d+>', 'N', line.split('\t')[0].strip())
    while re.search(r'<[^<>]*>', s):
        s = re.sub(r'<[^<>]*>', '', s)  # template arguments, which may contain commas
    s = re.sub(r"`[^']*'[^']*''", 'N', s)
    mnemonic, _, operands = s.partition(' ')
    operands = re.sub(r'\[[^\]]*\]', '[X]', operands)
    return mnemonic + ' ' + ','.join(o.strip() if REGISTER_OR_MEMORY.fullmatch(o) else 'X'
                                     for o in operands.split(',') if operands)


def main():
    name_filter = sys.argv[1] if len(sys.argv) > 1 else ''
    entries = [e for e in common.load_diff().values() if 'dynamic ' in e['name'] and name_filter in e['name']]
    full = names_only = 0
    real = []
    for e in entries:
        if float(e['matching']) >= 1:
            full += 1
            continue
        differs = False
        for hunk in e['diff']:
            for block in hunk[1]:
                if 'both' not in block and ([shape(x[1]) for x in block.get('orig', [])]
                                            != [shape(x[1]) for x in block.get('recomp', [])]):
                    differs = True
        if differs:
            real.append(e)
        else:
            names_only += 1
    print('%d generated functions: %d at 100%%, %d differ only in names, %d differ in instructions'
          % (len(entries), full, names_only, len(real)))
    for e in real:
        print('  %s %5.1f%%  %s' % (e['address'], 100 * float(e['matching']), e['name']))
    sys.exit(1 if real else 0)


if __name__ == '__main__':
    main()
