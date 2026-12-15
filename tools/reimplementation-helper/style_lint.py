"""Report deviations from REIMPLEMENTATION_STYLE_GUIDE.md in reimplemented .cpp files.

This is an advisory reader, not a gate. The guide's overriding rule is that the
match comes first, so a deviation is often deliberate: the ugly form is the one
that matched. Every finding here is a question ("is this one of those?"), never
an instruction, and rule 21 is the answer when it is -- leave a comment saying
what was measured.

Only mechanically decidable rules are implemented. Rules that need a judgement
about what a value means (6 const, 12 strings beyond the obvious, 16 naming
quality, 18 which enum) are either left out or reported as a plain count.
clang-format (rule 0) is already enforced by cpp-linter and is not repeated.

Usage:
    python -I tools/reimplementation-helper/style_lint.py FILE.cpp [FILE.cpp ...]
    python -I tools/reimplementation-helper/style_lint.py --from-stdin < filelist

Options:
    --markdown PATH   write a markdown report (default: stdout text only)
    --max-per-rule N  findings listed per rule in the markdown (default 10)

Exit status is 0 unless the tool itself failed: a deviation is not an error.
"""

import os, re, sys

GUIDE = 'REIMPLEMENTATION_STYLE_GUIDE.md'
# a relative link does not resolve inside a PR comment, so CI passes the blob URL
GUIDE_URL = os.environ.get('GUIDE_URL', GUIDE)

# Ghidra's invented names (rule 16). Deliberately anchored on the decompiler's
# own prefixes, so a hand-written name is never flagged for looking short.
DECOMP_NAME = re.compile(
    r'\b(?:[a-z]{0,3}[A-Z]{0,2}(?:Var|Stack)\d+'
    r'|local_[0-9a-fA-F]+'
    r'|(?:in|unaff|extraout)_[A-Za-z0-9_]+'
    r'|[a-z]{0,3}[A-Z]{0,2}Stack_[0-9a-fA-F]+'
    r'|LAB_[0-9a-fA-F]+'
    r'|switchD_[0-9a-fA-F]+_\w+'
    r'|(?:DAT|UNK|FUN|SUB)_[0-9a-fA-F]{6,})\b'
)
STRING_LIT = re.compile(r'"(?:[^"\\\n]|\\.)*"')
CHAR_LIT = re.compile(r"'(?:[^'\\\n]|\\.)*'")


def strip_block_comments(text):
    """Blank out /* ... */ while keeping every newline, so line numbers hold."""
    return re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)


def strip_noise(line):
    """Blank out comments and literals so a pattern cannot match inside them."""
    line = re.sub(r'//.*$', '', line)
    line = STRING_LIT.sub('""', line)
    line = CHAR_LIT.sub("''", line)
    return line


def function_close_indent(lines):
    """-> indent of the function's own closing brace, by the file's own shape.

    Files sit in two nested namespaces, so the function body is indented 8 and
    its closing brace 4. Rather than assume that, read it off the line after the
    '// FUNCTION:' marker.
    """
    for i, line in enumerate(lines):
        if '// FUNCTION:' in line:
            return len(line) - len(line.lstrip())
    return 4


def asm_lines(code):
    """-> indices of the lines inside `__asm { ... }` blocks and single-line `__asm` statements.

    Their numbers are instruction operands, not C constants, so rules 11 and 18 do not apply.
    """
    inside, depth, on = set(), 0, False
    for i, line in enumerate(code):
        if re.search(r'\b_?_asm\b', line):
            inside.add(i)
            if '{' in line:
                depth = line.count('{') - line.count('}')
                on = depth > 0
            elif line.strip() in ('__asm', '_asm'):
                on, depth = True, 0
            continue
        if on:
            inside.add(i)
            depth += line.count('{') - line.count('}')
            if depth <= 0 and '}' in line:
                on = False
    return inside


SELF_ASSIGN = re.compile(r'(?m)^([ \t]*)(\*?(?:\w|::|->|\.|\[[^\]\n;]*\])+)\s*=\s*([^;{}]*?);')
PREC = {'*': 5, '/': 5, '%': 5, '+': 6, '-': 6, '<<': 7, '>>': 7, '<': 9, '>': 9, '<=': 9, '>=': 9, '==': 10,
        '!=': 10, '&': 11, '^': 12, '|': 13, '&&': 14, '||': 15, '?': 16}
OP_TOKEN = re.compile(r'<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%<>&^|?]')


def top_ops(e):
    """The binary operators of expression e outside brackets (a unary sign or `*` after an operator skipped)."""
    ops, depth, i, prev = [], 0, 0, ''
    while i < len(e):
        c = e[i]
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
        elif depth == 0:
            if e.startswith('->', i):
                i, prev = i + 2, 'x'
                continue
            m = OP_TOKEN.match(e, i)
            if m:
                if prev and prev not in '([' and prev != 'op':
                    ops.append(m.group(0))
                prev = 'op'
                i += len(m.group(0))
                continue
        if not c.isspace():
            prev = c
        i += 1
    return ops


def check_file(path, text):
    """-> [(rule, line_no, message)] for one file."""
    out = []
    lines = text.splitlines()
    code = [strip_noise(l) for l in strip_block_comments(text).splitlines()]
    base = os.path.basename(path)
    stem = base[:-4] if base.endswith('.cpp') else base
    fn_indent = function_close_indent(lines)

    def reasoned(i):
        # a `//` comment on the line above gives the reason a form the match needs is kept (style guide rule 21)
        # a statement clang-format wrapped (`x\n    = ...`) takes the reason above its first line
        while i > 0 and re.match(r'\s*(?:[-+*/%&|^]?=[^=]|&&|\|\||[-+*/%&|^?:])', lines[i]) \
                and not lines[i - 1].lstrip().startswith(('//', '/*')) and not lines[i - 1].rstrip().endswith((';', '{', '}')):
            i -= 1
        return i > 0 and lines[i - 1].lstrip().startswith(('//', '/*'))
    body_indent = ' ' * (fn_indent + 4)
    close_brace = ' ' * fn_indent + '}'

    # --- rule 1: the decompiler's trailing return; -------------------------
    # Only the function's own: a return; at body indent whose next code line is
    # the function's closing brace. An early return sits deeper or is followed
    # by more statements.
    for i, line in enumerate(code):
        if line.rstrip() != body_indent + 'return;':
            continue
        nxt = next((code[j] for j in range(i + 1, len(code)) if code[j].strip()), '')
        if nxt.rstrip() == close_brace:
            out.append((1, i + 1, 'trailing `return;` in a void function'))

    # --- rule 15: + -1 ------------------------------------------------------
    for i, line in enumerate(code):
        if re.search(r'[-+]\s*\+\s*-|\+\s*-\s*\d', line):
            out.append((15, i + 1, 'writes `+ -N`; the readable form is `- N`'))

    # --- rule 29: self-operations ------------------------------------------
    # `x = x op e;` (clang-format may have wrapped it) where `x op= e` means the same: e holds no top-level
    # operator that binds looser than op, nor the same op unless it is associative.
    joined = '\n'.join(code)
    starts = [0]
    for l in code:
        starts.append(starts[-1] + len(l) + 1)
    in_asm = asm_lines(code)
    for m in SELF_ASSIGN.finditer(joined):
        i = next(k for k in range(len(starts)) if starts[k + 1] > m.start(2))
        lhs = re.sub(r'\s+', '', m.group(2))
        if i in in_asm or re.match(r'(return|case|else)\b', lhs) or reasoned(i):
            continue
        rhs = re.sub(r'\s+', '', m.group(3))
        for op in ('<<', '>>', '+', '-', '*', '|', '&', '^'):
            if not rhs.startswith(lhs + op) or rhs[len(lhs) + len(op):][:1] in (op[-1], '='):
                continue
            e = rhs[len(lhs) + len(op):]
            if all(PREC[o] < PREC[op] or (o == op and op in '+*|&^') for o in top_ops(e)):
                out.append((29, i + 1, '`%s = %s%s...`; write `%s %s= ...`' % (lhs, lhs, op, lhs, op)))
            break

    # --- rule 16: decompiler names -----------------------------------------
    names = {}
    for i, line in enumerate(code):
        for m in DECOMP_NAME.finditer(line):
            n = m.group(0)
            # DAT_ globals are this project's own naming for the real globals.
            if n.startswith('DAT_'):
                continue
            names.setdefault(n, i + 1)
    for n, ln in sorted(names.items(), key=lambda kv: kv[1]):
        out.append((16, ln, 'decompiler name `%s`' % n))

    # --- rule 9: while / do-while ------------------------------------------
    def do_condition(i):
        """The condition of the `do {` loop opening on line i, from its `} while (...);`."""
        depth = 0
        for k in range(i, len(code)):
            depth += code[k].count('{') - code[k].count('}')
            if depth <= 0:
                tail = re.search(r'\}\s*while\s*\((.*)\)\s*;', ' '.join(code[k:k + 3]))
                return tail.group(1).strip() if tail else ''
        return ''

    for i, line in enumerate(code):
        if re.search(r'\bdo\s*\{', line):
            # Only a counted loop from a literal start towards a literal or countof bound it already satisfies
            # compiles the same as a for (the entry test folds away); any other do/while keeps its unconditional
            # first pass, which a for would have to test (guide, rule 9).
            c = re.fullmatch(r'(\w+)\s*(<|<=|>|>=|!=)\s*(-?\d+|countof\(.*\))', do_condition(i))
            init = c and i > 0 and re.search(r'\b%s\s*=\s*-?\d+\s*;\s*$' % c.group(1), code[i - 1])
            if init and not reasoned(i) and not reasoned(i - 1):
                out.append((9, i + 1, 'counted `do`-loop; the guide asks for a `for`'))
        elif re.search(r'(^|[^\w.])while\s*\(', line) and '} while' not in line:
            # `while (c)` stays unless it is a counted loop: the counter set to a literal just before and stepped
            # as the body's last statement, which is what a for says (`for (; c;)` is only noise)
            c = re.search(r'while\s*\(\s*(\w+)\s*(?:<|<=|>|>=|!=)', line)
            init = c and i > 0 and re.search(r'\b%s\s*=\s*-?\d+\s*;\s*$' % c.group(1), code[i - 1])
            if init:
                depth, k = 0, i
                for k in range(i, len(code)):
                    depth += code[k].count('{') - code[k].count('}')
                    if depth <= 0:
                        break
                last = next((code[j] for j in range(k - 1, i, -1) if code[j].strip()), '')
                v = re.escape(c.group(1))
                if re.match(r'\s*(?:%s\s*(?:\+\+|--|[-+]=)|(?:\+\+|--)%s)' % (v, v), last) and not reasoned(i):
                    out.append((9, i + 1, 'counted `while`-loop; the guide asks for a `for`'))

    # --- no goto (AGENTS.md) -----------------------------------------------
    for i, line in enumerate(code):
        g = re.search(r'\bgoto\s+(\w+)', line)
        # the reason may sit above the goto, above its label, or above a label just before it (one comment for a
        # shared tail with two entry points)
        label = next((k for k, l in enumerate(code) if g and re.match(r'\s*%s\s*:(?!:)' % g.group(1), l)), None)
        near = [] if label is None else [k for k in range(max(0, label - 5), label + 1)
                                         if re.match(r'\s*\w+\s*:(?!:)\s*;?\s*$', code[k])]
        # the goto of a brace-less `if (...)` takes the reason above that if
        guard = i - 1 if i > 0 and re.match(r'\s*(?:\}\s*else\s+)?if\s*\(.*\)\s*$', code[i - 1]) else None
        if g and not reasoned(i) and not (guard is not None and reasoned(guard)) and not any(reasoned(k) for k in near):
            out.append((20, i + 1, '`goto`; check how many predecessors the target has first'))

    # --- rule 11 / 18: magic addresses and hex constants -------------------
    # A big hex number is only an address if it is used like one. A literal
    # masked with &, |, ^ or ~ is a bit flag however large it is, and belongs
    # to rule 18 (give it its name) rather than rule 11.
    asm = asm_lines(code)
    for i, line in enumerate(code):
        if '// FUNCTION:' in lines[i] or i in asm:
            continue
        masked = re.search(r'[&|^~]', line) is not None
        for m in re.finditer(r'\b0x([0-9a-fA-F]+)\b', line):
            v = int(m.group(1), 16)
            if v <= 0xFF:
                continue
            single_bit = v != 0 and (v & (v - 1)) == 0
            # An address in this project is written out in full, as the eight
            # digits of 0x00EE0FE8. Six digits of 0xffffff is a colour, and
            # value alone cannot tell the two apart.
            # All-ones and a byte repeated four times (0x01010101) are bit patterns, never an address.
            pattern = v == 0xFFFFFFFF or (v & 0xFF) * 0x01010101 == v
            spelled_as_address = len(m.group(1)) == 8 and not pattern
            # Hex is the right spelling for a mask and a colour: a run of two or more ones (0xfff, 0x7e0) or its
            # complement within the literal's width (0xfffe, 0xffff0000) is a field mask rather than a flag that
            # wants a name, and six digits is an RGB colour.
            width = (1 << (4 * len(m.group(1).lstrip('0') or '0'))) - 1
            def run(x):
                x >>= (x & -x).bit_length() - 1 if x else 0
                return x > 1 and x & (x + 1) == 0
            field_mask = masked and (run(v) or run(~v & width))
            colour = len(m.group(1)) == 6
            # two small 16-bit halves (0xa0022, 0x00010001) read as the pair they are only in hex
            halves = 0 < v >> 16 < 0x100 and 0 < v & 0xFFFF < 0x100
            explained = reasoned(i) or '//' in lines[i]
            if 0x400000 <= v and spelled_as_address and not masked and not single_bit:
                out.append((11, i + 1, 'literal address `0x%X`' % v))
            elif not (pattern or field_mask or colour or halves or explained):
                out.append((18, i + 1, 'hex constant `0x%X`; use a name, or decimal' % v))

    # A layer of named flags wants the names however small the mask: `LogicLayer[t] & 8` is L_PLAIN2_AND_PITCH.
    for i, line in enumerate(code):
        if i in asm or not re.search(r'\b(?:LogicLayer|Logic2Layer|MiscDisplayLayer)\[', line):
            continue
        for m in re.finditer(r'(?:[&|^]=?|~)\s*\(?\s*(0x[0-9a-fA-F]+|[1-9]\d*)\b(?!\s*[\]*/%+-])', line):
            if not (reasoned(i) or '//' in lines[i]):
                out.append((18, i + 1, 'layer mask `%s`; use its LogicHelpers name' % m.group(1)))

    # --- rule 22: (uint) range trick ---------------------------------------
    for i, line in enumerate(code):
        if re.search(r'\((?:uint|unsigned int|uint32_t)\)\s*\([^()]*[-+][^()]*\)\s*[<>]', line) and not reasoned(i):
            out.append((22, i + 1, 'unsigned range trick; spell the two bounds out'))

    # --- rule 2: cast on a returned comparison -----------------------------
    for i, line in enumerate(code):
        if re.search(r'\breturn\s*\((?:uint|int|BOOL|BOOLEnum)\)\s*\(.*(?:==|!=|<=|>=|<|>)', line):
            out.append((2, i + 1, 'cast on a returned comparison'))

    # --- rule 23: ternary ---------------------------------------------------
    # Rule 23 is about one shape: an if-else chain whose final `else` holds a single assignment with a
    # ternary, which should be one more `else if`. A ternary anywhere else is not what the rule asks about.
    for i, line in enumerate(code):
        if not re.search(r'\}\s*else\s*\{\s*$', line):
            continue
        j = i + 1
        while j < len(code) and not code[j].strip():
            j += 1
        k = j
        while k < len(code) and not code[k].rstrip().endswith(';') and '{' not in code[k]:
            k += 1
        stmt = ' '.join(code[j:k + 1])
        after = k + 1
        while after < len(code) and not code[after].strip():
            after += 1
        # a ternary nested in parentheses (a clamp inside a sum) is not the chain's choice
        top = stmt
        while re.search(r'\([^()]*\)', top):
            top = re.sub(r'\([^()]*\)', '_', top)
        commented = any('//' in l or '/*' in l for l in lines[j:k + 1])
        if (after < len(code) and code[after].strip().startswith('}') and '{' not in stmt
                and re.search(r'[^:]\?[^:].*[^:]:[^:]', top) and not reasoned(j) and not commented):
            out.append((23, j + 1, 'ternary ending an if-else chain; extend the chain with `else if`'))

    # --- rule 8 / 10: a for-loop stepping by more than one -----------------
    for i, line in enumerate(code):
        m = re.search(r'\bfor\s*\(.*;.*;\s*(\w+)\s*\+=\s*([2-9])\s*\)', line)
        # A stride is only an unroll when the body covers the skipped values itself: it indexes var + 1 ..
        # var + N-1, or runs an inner loop of N. Walking the four straight directions or every other row is not.
        body = ' '.join(code[i + 1:i + 16]) if m else ''
        unrolled = m and (re.search(r'\b%s\s*\+\s*[1-9]\b' % re.escape(m.group(1)), body)
                          or re.search(r'\bfor\s*\([^;]*;[^;]*<\s*%s\s*;' % m.group(2), body))
        if unrolled and not reasoned(i):
            out.append((8, i + 1, 'loop steps by %s; try the plain loop and let MSVC unroll' % m.group(2)))

    # --- rule 24: a declaration with no initialiser ------------------------
    # Two legitimate forms are not deviations and are excluded: an out-param,
    # whose address is taken, and a value assigned in every arm of an if-else
    # chain, which cannot be folded into its declaration at all. What is left
    # is the declare-then-assign-once shape rule 24 is actually about.
    # A third: the one assignment sits in a nested block or a for header while the
    # variable is still read after that block or loop, so a declaration there
    # would go out of scope before its last use.
    def folds_out_of_scope(decl, name):
        flat = '\n'.join(code[decl + 1:])
        st = re.search(r'\b%s\s*=(?!=)' % re.escape(name), flat)
        if not st:
            return False
        depth_at = [0] * (len(flat) + 1)
        d = 0
        for k, ch in enumerate(flat):
            depth_at[k] = d
            d += (ch == '{') - (ch == '}')
        depth_at[len(flat)] = d
        # read before the store (a value carried round a loop), or stored inside an expression (an if test, a
        # for condition): neither is a declaration waiting to be folded
        if re.search(r'\b%s\b' % re.escape(name), flat[:st.start()]):
            return True
        before = flat[:st.start()]
        if not re.search(r'(^|[;{}]|for\s*\()\s*$', before) or re.search(r'for\s*\([^)]*;\s*$', before):
            return True
        start, need = st.start(), depth_at[st.start()]
        if re.search(r'for\s*\(\s*$', flat[:start]):
            # a for-header store: the folded declaration would live in the loop
            start = flat.find('{', start)
            need += 1
        for use in re.finditer(r'\b%s\b' % re.escape(name), flat[start:]):
            if min(depth_at[start:start + use.start() + 1]) < need:
                return True
        return False

    for i, line in enumerate(code):
        m = re.match(r'\s*(?:int|short|char|long|uint|ushort|byte|float|double|BOOLEnum)\s+(\w+)\s*;\s*$', line)
        if not m:
            continue
        name = m.group(1)
        if re.search(r'&\s*%s\b' % re.escape(name), text):
            continue
        stores = sum(
            len(re.findall(r'\b%s\s*=(?!=)' % re.escape(name), c)) for j, c in enumerate(code) if j != i
        )
        # one reason above a block of declarations covers the whole block
        top = i
        while top > 0 and re.match(r'\s*[\w:]+(?:\s*\*)?\s+\*?\w+(?:\[[^\]]*\])*(?:\s*=[^;]*)?;\s*$', code[top - 1]):
            top -= 1
        if stores == 1 and not folds_out_of_scope(i, name) and not reasoned(top):
            out.append((24, i + 1, 'declare `%s` where it is first assigned' % name))

    # --- rule 14: the first include is your own class ----------------------
    # The folder is the class (rule 13), so that is what the first include has
    # to name. Both the '../Class.hpp' and the full 'OpenSHC/.../Class.hpp'
    # spelling are accepted: 325 files on main use the latter, so treating it
    # as a deviation would be reporting the project's own habit back at it.
    own_class = os.path.basename(os.path.dirname(path))
    first = next((l for l in lines if l.lstrip().startswith('#include')), None)
    if first is not None and own_class:
        want = ('/%s.hpp"' % own_class, '/%s.func.hpp"' % own_class,
                '"%s.hpp"' % own_class, '"%s.func.hpp"' % own_class)
        if not any(w in first for w in want):
            out.append((14, lines.index(first) + 1,
                        'first include is not `%s`; the folder is the class' % own_class))

    # --- rule 13: one function per file, named after the file --------------
    markers = [i for i, l in enumerate(lines) if '// FUNCTION:' in l]
    defined = []
    for i in markers:
        sig = ' '.join(lines[i + 1 : i + 3])
        m = re.search(r'(?:[A-Za-z_]\w*::)*([A-Za-z_~]\w*)\s*\(', sig)
        if m:
            defined.append((i + 2, m.group(1)))
    # a constructor or destructor lives in Constructor_<Class>.cpp / Destructor_<Class>.cpp
    special = set()
    for _, n in defined:
        special.update(('Constructor_' + n.lstrip('~'), 'Destructor_' + n.lstrip('~')))
    # a second overload adds a suffix: Constructor_MenuView_Reduced
    if defined and not any(stem == sp or stem.startswith(sp + '_') for sp in special) and not any(
            n == stem or n.startswith(stem + '_') or stem.startswith(n + '_') for _, n in defined):
        out.append((13, defined[0][0], 'none of %s matches the file name `%s`'
                    % (', '.join('`%s`' % n for _, n in defined), stem)))

    out.sort(key=lambda f: (f[1], f[0]))
    return out


RULE_TITLES = {
    1: 'Drop the decompiler trailing `return;`',
    2: 'No cast on a returned comparison',
    8: 'Let the compiler unroll',
    9: 'Prefer `for` over `while`/`do`',
    11: 'No magic addresses',
    13: 'One function per file, named after it',
    14: 'The shape of a file',
    15: 'Write `- 1`, not `+ -1`',
    16: 'Give variables a name that says what they hold',
    18: 'Use the name, not the number',
    20: 'Keep nesting low; no `goto`',
    22: 'Prefer descriptive code',
    23: 'Prefer if-else over ternary',
    24: 'Declare variables upon first use',
    29: 'Use self-operations (`x += 4`, `x++`)',
}


def markdown(findings_by_file, max_per_rule, checked):
    by_rule = {}
    for path, findings in findings_by_file.items():
        for rule, ln, msg in findings:
            by_rule.setdefault(rule, []).append((path, ln, msg))
    total = sum(len(v) for v in by_rule.values())

    lines = ['<!-- style-lint -->', '**Style guide reading** (advisory, posted once)', '']
    if not total:
        lines.append(
            'Nothing to report: the %d reimplemented `.cpp` file(s) in this PR show no mechanically '
            'detectable deviation from [%s](%s).' % (checked, GUIDE, GUIDE_URL)
        )
        lines.append('')
        return '\n'.join(lines)

    lines.append(
        '%d possible deviation(s) from [%s](%s) across %d of the %d reimplemented `.cpp` file(s) '
        'in this PR.' % (total, GUIDE, GUIDE_URL, len(findings_by_file), checked)
    )
    lines.append('')
    lines.append(
        '**The match comes first.** Where the ugly form is what matched, it stays -- that is the '
        'guide\'s own overriding rule, and rule 21 asks for a one-line comment saying what was '
        'measured so the next reader does not retry it. This report is posted once, when the PR '
        'opens, and is not repeated on later pushes.'
    )
    lines.append('')
    lines.append('| rule | what it asks | hits |')
    lines.append('| --- | --- | --- |')
    for rule in sorted(by_rule):
        lines.append('| %d | %s | %d |' % (rule, RULE_TITLES.get(rule, '?'), len(by_rule[rule])))
    lines.append('')
    lines.append('<details><summary>Where</summary>')
    lines.append('')
    for rule in sorted(by_rule):
        hits = by_rule[rule]
        lines.append('**Rule %d — %s**' % (rule, RULE_TITLES.get(rule, '?')))
        lines.append('')
        for path, ln, msg in hits[:max_per_rule]:
            lines.append('- `%s:%d` — %s' % (path, ln, msg))
        if len(hits) > max_per_rule:
            lines.append('- _... and %d more_' % (len(hits) - max_per_rule))
        lines.append('')
    lines.append('</details>')
    lines.append('')
    return '\n'.join(lines)


def main(argv):
    max_per_rule = 10
    md_path = None
    paths = []
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == '--markdown':
            i += 1
            md_path = argv[i]
        elif a == '--max-per-rule':
            i += 1
            max_per_rule = int(argv[i])
        elif a == '--from-stdin':
            paths.extend(p.strip() for p in sys.stdin.read().split() if p.strip())
        else:
            paths.append(a)
        i += 1

    # Only reimplemented sources are in scope: generated headers are not.
    paths = [p.replace('\\', '/') for p in paths]
    paths = [p for p in paths if p.endswith('.cpp') and p.startswith('src/OpenSHC/')]

    findings_by_file = {}
    for p in sorted(set(paths)):
        if not os.path.exists(p):
            continue
        text = open(p, encoding='utf-8', errors='replace').read()
        f = check_file(p, text)
        if f:
            findings_by_file[p] = f

    total = sum(len(v) for v in findings_by_file.values())
    print('files checked: %d' % len(paths))
    print('files with findings: %d' % len(findings_by_file))
    print('findings=%d' % total)
    for p in sorted(findings_by_file):
        for rule, ln, msg in findings_by_file[p]:
            print('  %s:%d rule %d: %s' % (p, ln, rule, msg))

    if md_path:
        with open(md_path, 'w', encoding='utf-8', newline='\n') as f:
            f.write(markdown(findings_by_file, max_per_rule, len(paths)))
        print('wrote %s' % md_path)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
