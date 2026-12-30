"""Behaviour-preserving source variants of one function, for pressure_search.py --auto.

Each transformation changes only how the source is written, never what it does, so any variant the
search keeps can be committed after reading it. They target what the register allocator sees: which
values are live where (statement order, scope), how many candidates there are (a cached read or not),
and the order and form the front end hands on (operand order, compare spelling, local types).

Works on text, one function body at a time. The parsing is deliberately simple: statements are
`...;` runs at brace depth 0 within one block, and anything it does not understand is left alone.
Every variant still has to compile, and pressure_search discards the ones that do not.

  swap        two adjacent independent statements (no shared written name, no call or store on
              both sides): the reorder that moved a read past an idiv in spawnMotherOrChild
  hoist       `T x = e;` inside a nested block -> `T x;` at the top of the function plus `x = e;`
              (2000-era declaration style: longer scope, same live range)
  cache       an expression read two or more times in one block with nothing stored in between ->
              `int const _cN = expr;` before the first use (marked `cache?`: the int type can change
              the signedness of a compare on an unsigned field - read the variant)
  inline      a `T const x = e;` read exactly once, with no store or call between, -> e at its use
  commute     `a == b` / `a != b` written the other way round
  bound       `x < 1` <-> `x <= 0`, `x > -1` <-> `x >= 0` style spellings of the same compare
  widen       a `short`/`char`/`unsigned short`/`unsigned char` local whose value is only compared
              or stored -> `int` (marked `widen?`: read the variant, an overflow could differ)
  arms        `if (c) {A} else {B}` -> `if (!c) {B} else {A}`, a single compare flipped in place
              (`a == b` -> `a != b`), anything else wrapped in `!(...)`: which arm is laid out first
  orjoin      two arms of an if/else-if chain with textually identical bodies -> one arm under
              `c1 || c2`. Adjacent arms always; arms further apart only when every condition in
              between and both of theirs are `X == constant` on the same side-effect-free X with
              distinct constants, so no test can be skipped. An `||` arm is laid out after the
              rest of the chain (msvc-backend.md, "Block layout")
  orsplit     `if (a || b) {A}` -> `if (a) {A} else if (b) {A}`, the body written out twice: one
              inline arm per test, the later copies cross-jumped into the first
"""

import re

ID = re.compile(r'[A-Za-z_]\w*')
KEYWORDS = {'if', 'else', 'for', 'while', 'do', 'switch', 'case', 'default', 'return', 'break', 'continue',
            'goto', 'int', 'short', 'char', 'long', 'unsigned', 'signed', 'const', 'uint', 'ushort', 'uchar',
            'byte', 'dword', 'word', 'bool', 'void', 'float', 'double', 'sizeof', 'true', 'false', 'this'}
CONTROL = re.compile(r'^\s*(if|else|for|while|do|switch|case|default|return|break|continue|goto|\{|\})\b')
LABEL = re.compile(r'(?:^|\n)\s*[A-Za-z_]\w*\s*:(?!:)')
ASSIGN = re.compile(r'(?<![=!<>])=(?!=)|\+\+|--|[-+*/%&|^]=|<<=|>>=')
CALL = re.compile(r'\b(?!if\b|for\b|while\b|switch\b|return\b|sizeof\b)[A-Za-z_]\w*\s*\(|MACRO_CALL')
TYPE = r'(?:unsigned\s+|signed\s+)?(?:int|short|char|long|uint|ushort|uchar|byte|dword|word|bool|[A-Z]\w*)'
DECL = re.compile(r'^(\s*)(' + TYPE + r')(\s+const)?\s+(\*?\s*)([A-Za-z_]\w*)\s*=\s*(.+);\s*$', re.S)


def function_span(text, name):
    """(start, end) of the body of the function marked `// FUNCTION:` whose name is NAME, braces included."""
    for m in re.finditer(r'// FUNCTION: STRONGHOLDCRUSADER 0x[0-9A-Fa-f]+[^\n]*\n[^\n(]*?\b' + re.escape(name)
                         + r'\s*\(', text):
        i = text.index('{', m.end())
        depth = 0
        for j in range(i, len(text)):
            if text[j] == '{':
                depth += 1
            elif text[j] == '}':
                depth -= 1
                if depth == 0:
                    return i, j + 1
    raise ValueError('no body for ' + name)


def statements(body, base):
    """Simple statements: (start, end, text, block_id), absolute offsets, one per `...;` at depth 0
    of its block, skipping control statements, `for (...)` headers and string/char literals."""
    out = []
    stack = [0]
    next_id = 1
    i = 0
    start = None
    paren = 0
    n = len(body)
    while i < n:
        c = body[i]
        if c in '"\'':
            j = i + 1
            while j < n and body[j] != c:
                j += 2 if body[j] == '\\' else 1
            i = j + 1
            continue
        if body.startswith('//', i):
            i = body.find('\n', i)
            i = n if i < 0 else i
            continue
        if c == '(':
            paren += 1
        elif c == ')':
            paren -= 1
        elif c == '{' and paren == 0:
            stack.append(next_id)
            next_id += 1
            start = None
        elif c == '}' and paren == 0:
            stack.pop()
            start = None
        elif c == ';' and paren == 0:
            if start is not None:
                s = body[start:i + 1]
                if not CONTROL.match(s) and s.strip():
                    out.append((base + start, base + i + 1, s, stack[-1]))
            start = None
        elif not c.isspace() and start is None and paren == 0:
            # back up to the line start so indentation travels with the statement
            ls = body.rfind('\n', 0, i) + 1
            start = ls if body[ls:i].strip() == '' else i
        i += 1
    return out


def names(s):
    return {t for t in ID.findall(s) if t not in KEYWORDS}


def written(s):
    """Names written by a statement: the left side of each assignment, ++/--, and a declaration."""
    w = set()
    d = DECL.match(s)
    if d:
        w.add(d.group(5))
    for part in re.split(r';', s):
        m = ASSIGN.search(part)
        if m and not d:
            w |= names(part[:m.start()])
        for mm in re.finditer(r'(\+\+|--)\s*([A-Za-z_]\w*)|([A-Za-z_]\w*)\s*(\+\+|--)', part):
            w.add(mm.group(2) or mm.group(3))
    return w


def stores_memory(s):
    """True if the statement writes through anything but a plain local name."""
    d = DECL.match(s)
    m = ASSIGN.search(s)
    if d or not m:
        return False
    lhs = s[:m.start()]
    return bool(re.search(r'[.\[\]>*]', lhs))


INCDEC = re.compile(r'(?:\+\+|--)\s*(\w+)|(\w+)\s*(?:\+\+|--)')


def stored_member(s):
    """The member or array name a memory store writes, or None when it writes through a pointer."""
    lhs = s[:ASSIGN.search(s).start()]
    if lhs.strip().startswith('*') or '->' in lhs.replace('this->', ''):
        return None
    m = re.search(r'(\w+)\s*(?:\[[^\[\]]*(?:\[[^\[\]]*\][^\[\]]*)*\]\s*)*$', lhs.strip())
    return m.group(1) if m else None


def may_alias(store, other):
    """A store to one member can only change a read of that same member name; a store through a
    pointer is assumed to change any memory read."""
    member = stored_member(store)
    if member is None:
        return bool(re.search(r'[.\[]|->|\*', other))
    return bool(re.search(r'\b%s\b' % re.escape(member), other))


def independent(a, b):
    if CALL.search(a) and CALL.search(b):
        return False
    if (CALL.search(a) and stores_memory(b)) or (CALL.search(b) and stores_memory(a)):
        return False
    if CALL.search(a) and re.search(r'[.\[]', b) or CALL.search(b) and re.search(r'[.\[]', a):
        return False
    if stores_memory(a) and may_alias(a, b) or stores_memory(b) and may_alias(b, a):
        return False
    wa, wb = written_locals(a), written_locals(b)
    return not (wa & (names(b) | wb)) and not (wb & names(a))


def written_locals(s):
    """written(s) without the names on the path of a memory store, which may_alias covers;
    a local stepped with ++/-- inside the statement still counts."""
    w = written(s)
    if stores_memory(s):
        stepped = {x for pair in INCDEC.findall(s) for x in pair if x}
        w -= names(s[:ASSIGN.search(s).start()]) - stepped
    return w


def _swap(text, sts):
    for k in range(len(sts) - 1):
        (s1, e1, t1, b1), (s2, e2, t2, b2) = sts[k], sts[k + 1]
        if b1 != b2 or text[e1:s2].strip():
            continue
        # a statement that carries a goto label: moving it moves the jump target with it
        if LABEL.search(t1) or LABEL.search(t2):
            continue
        if not independent(t1, t2):
            continue
        new = text[:s1] + t2 + text[e1:s2] + t1 + text[e2:]
        yield 'swap %s | %s' % (_short(t1), _short(t2)), new


def _hoist(text, sts, span):
    top = text.index('{', span[0]) + 1
    indent = re.match(r'\n?(\s*)', text[top:]).group(1).replace('\n', '')
    for s, e, t, b in sts:
        if b == 1:
            continue
        d = DECL.match(t)
        if not d or d.group(4).strip():
            continue
        name = d.group(5)
        if len(re.findall(r'\b%s\b' % re.escape(name), text[span[0]:span[1]])) and \
                len(re.findall(r'(?:^|[;{}]\s*)' + TYPE + r'(?:\s+const)?\s+' + re.escape(name) + r'\b',
                               text[span[0]:span[1]], re.M)) > 1:
            continue
        repl = '%s%s = %s;' % (d.group(1), name, d.group(6))
        new = text[:s] + repl + text[e:]
        new = new[:top] + '\n%s%s %s;' % (indent, d.group(2), name) + new[top:]
        yield 'hoist %s' % name, new


CAST = re.compile(r'\(\s*(?:unsigned\s+|signed\s+)?(?:int|short|char|long|uint|ushort|uchar|byte|dword|word|bool)\s*\)\s*$')


def postfix_end(s, i):
    """End of the postfix expression starting at s[i]: names, ::, ., ->, and balanced [] / () groups."""
    n = len(s)
    while i < n:
        m = re.match(r'[A-Za-z_0-9]+', s[i:])
        if m:
            i += m.end()
            continue
        if s.startswith('::', i) or s.startswith('->', i):
            i += 2
            continue
        if s[i] == '.':
            i += 1
            continue
        if s[i] in '[(':
            depth, j = 0, i
            while j < n:
                if s[j] in '[(':
                    depth += 1
                elif s[j] in '])':
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            i = j + 1
            continue
        break
    return i


def postfix_start(s, j):
    """Start of the postfix expression ending just before s[j], including a leading cast."""
    i = j
    while i > 0:
        c = s[i - 1]
        if c.isalnum() or c in '_.':
            i -= 1
            continue
        if s[i - 2:i] in ('::', '->'):
            i -= 2
            continue
        if c in '])':
            depth, k = 0, i - 1
            while k >= 0:
                if s[k] in '])':
                    depth += 1
                elif s[k] in '[(':
                    depth -= 1
                    if depth == 0:
                        break
                k -= 1
            if c == ')' and not (k > 0 and (s[k - 1].isalnum() or s[k - 1] == '_')):
                break                       # a parenthesised group or a cast, not a call
            i = k
            continue
        break
    m = CAST.search(s[:i])
    if m and i > 0:
        i = m.start()
    return i


def _accesses(t):
    """Maximal global/member access expressions in T that contain no call."""
    out = []
    for m in re.finditer(r'\b(?:DAT_\w+::instance|this\s*->)', t):
        a = m.start()
        if a > 0 and (t[a - 1].isalnum() or t[a - 1] in '_.:>'):
            continue
        e = postfix_end(t, a)
        expr = t[a:e]
        if '(' in expr or expr.rstrip().endswith(('instance', '->')):
            continue
        out.append(expr)
    return out


def _cache(text, sts, counter):
    by_block = {}
    for st in sts:
        by_block.setdefault(st[3], []).append(st)
    for blk, run in by_block.items():
        seen = {}
        for idx, (s, e, t, b) in enumerate(run):
            for expr in _accesses(t):
                seen.setdefault(expr, []).append(idx)
        for expr, idxs in seen.items():
            if len(idxs) < 2:
                continue
            first, last = idxs[0], idxs[-1]
            between = run[first:last + 1]
            if any(stores_memory(x[2]) or CALL.search(x[2]) for x in between[:-1]):
                continue
            if any(written(x[2]) & names(expr) for x in between[:-1]):
                continue
            if any(ASSIGN.search(x[2]) and expr in x[2][:ASSIGN.search(x[2]).start()] for x in between):
                continue
            s0, end = run[first][0], run[last][1]
            seg = text[s0:end]
            parts, pos = [], 0
            for a in [mm.start() for mm in re.finditer(re.escape(expr), seg)]:
                if a < pos or (a > 0 and (seg[a - 1].isalnum() or seg[a - 1] in '_.:>')):
                    continue
                if postfix_end(seg, a) != a + len(expr):
                    continue
                parts.append(seg[pos:a])
                pos = a + len(expr)
            if len(parts) < 2:
                continue
            var = '_c%d' % counter[0]
            counter[0] += 1
            seg = var.join(parts + [seg[pos:]])
            indent = re.match(r'[ \t]*', run[first][2]).group(0)
            yield 'cache? %s' % _short(expr), text[:s0] + '%sint const %s = %s;\n' % (indent, var, expr) + seg + text[end:]


def _inline(text, sts, span):
    body = text[span[0]:span[1]]
    for k, (s, e, t, b) in enumerate(sts):
        d = DECL.match(t)
        if not d or not d.group(3):
            continue
        name, expr = d.group(5), d.group(6).strip()
        uses = [m.start() + span[0] for m in re.finditer(r'\b%s\b' % re.escape(name), body)]
        uses = [u for u in uses if not s <= u < e]
        if len(uses) != 1:
            continue
        u = uses[0]
        mid = [x for x in sts if e <= x[0] and x[1] <= u]
        if any(stores_memory(x[2]) or CALL.search(x[2]) or written(x[2]) & names(expr) for x in mid):
            continue
        if re.search(r'\b(for|while|do)\b', text[e:u]):
            continue
        new = text[:s] + text[e:u] + '(' + expr + ')' + text[u + len(name):]
        yield 'inline %s' % name, new


BOUNDARY_BEFORE = set('(|&,!;?:')
BOUNDARY_AFTER = set(')|&,;?:')
LEADING_CAST = re.compile(r'\(\s*(?:unsigned\s+|signed\s+)?(?:int|short|char|long|uint|ushort|uchar|byte|dword|word|bool)\s*\)\s*')


def _operand_right(s, i):
    """(start, end) of the operand at s[i] (after spaces): optional cast, optional minus, postfix expression."""
    while i < len(s) and s[i].isspace():
        i += 1
    a = i
    m = LEADING_CAST.match(s, i)
    if m:
        i = m.end()
    if i < len(s) and s[i] == '-':
        i += 1
    e = postfix_end(s, i)
    return (a, e) if e > i else (a, a)


def _left_operand(body, j):
    """(start, end) of the whole operand ending before body[j], or None if it is part of a larger expression."""
    k = j
    while k > 0 and body[k - 1].isspace():
        k -= 1
    a0 = postfix_start(body, k)
    if a0 == k:
        return None
    p = a0
    while p > 0 and body[p - 1].isspace():
        p -= 1
    if p > 0 and body[p - 1] not in BOUNDARY_BEFORE:
        return None
    return a0, k


def _ends_operand(body, q):
    while q < len(body) and body[q].isspace():
        q += 1
    return q >= len(body) or body[q] in BOUNDARY_AFTER


def _commute(text, span):
    body = text[span[0]:span[1]]
    for m in re.finditer(r'(==|!=)', body):
        left = _left_operand(body, m.start())
        b0, b1 = _operand_right(body, m.end())
        if left is None or b1 == b0 or not _ends_operand(body, b1):
            continue
        a0, a1 = left
        s, e = span[0] + a0, span[0] + b1
        lt, rt = ' '.join(body[a0:a1].split()), ' '.join(body[b0:b1].split())
        yield 'commute %s %s %s' % (_short(lt), m.group(1), _short(rt)), \
            text[:s] + '%s %s %s' % (rt, m.group(1), lt) + text[e:]


def _bound(text, span):
    """x < 1 <-> x <= 0 and friends, only where x is a whole operand."""
    body = text[span[0]:span[1]]
    pairs = {('<', '1'): ('<=', '0'), ('<=', '0'): ('<', '1'), ('>', '-1'): ('>=', '0'),
             ('>=', '0'): ('>', '-1'), ('>', '0'): ('>=', '1'), ('>=', '1'): ('>', '0')}
    for m in re.finditer(r'(<=|>=|<(?![<=])|>(?![>=]))\s*(-?\d+)\b', body):
        key = (m.group(1), m.group(2))
        if key not in pairs or (m.start() > 0 and body[m.start() - 1] in '<>-'):
            continue
        if _left_operand(body, m.start()) is None or not _ends_operand(body, m.end()):
            continue
        op, val = pairs[key]
        s, e = span[0] + m.start(), span[0] + m.end()
        a0 = _left_operand(body, m.start())[0]
        yield 'bound %s %s %s' % (_short(body[a0:m.start()]), m.group(1), m.group(2)), \
            text[:s] + '%s %s' % (op, val) + text[e:]


def _widen(text, sts):
    for s, e, t, b in sts:
        d = DECL.match(t)
        if not d or d.group(2) not in ('short', 'char', 'ushort', 'uchar', 'unsigned short', 'unsigned char',
                                        'byte', 'word'):
            continue
        new = text[:s] + t.replace(d.group(2), 'int', 1) + text[e:]
        yield 'widen? %s' % d.group(5), new


def _close(body, i):
    """Index just past the bracket matching body[i], skipping literals and comments; None if unbalanced."""
    pairs = {'(': ')', '{': '}', '[': ']'}
    stack, k = [], i
    while k < len(body):
        c = body[k]
        if body.startswith('//', k):
            k = body.find('\n', k)
            if k < 0:
                return None
            continue
        if body.startswith('/*', k):
            k = body.find('*/', k)
            if k < 0:
                return None
            k += 2
            continue
        if c in '"\'':
            k += 1
            while k < len(body) and body[k] != c:
                k += 2 if body[k] == '\\' else 1
        elif c in pairs:
            stack.append(pairs[c])
        elif c in ')}]':
            if not stack or stack.pop() != c:
                return None
            if not stack:
                return k + 1
        k += 1
    return None


NEGATE = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}


def negate(cond):
    """The negation of a condition, as a plain compare where that is one operator flip."""
    c = cond.strip()
    depth, ops, k = 0, [], 0
    while k < len(c):
        two = c[k:k + 2]
        if c[k] in '([{':
            depth += 1
        elif c[k] in ')]}':
            depth -= 1
        elif depth == 0:
            if two in ('&&', '||') or c[k] == '?':
                return '!(%s)' % c
            if two in ('==', '!=', '<=', '>='):
                ops.append((k, two))
                k += 2
                continue
            if two in ('<<', '>>', '->'):
                k += 2
                continue
            if c[k] in '<>':
                ops.append((k, c[k]))
            elif c[k] == '=':
                return '!(%s)' % c
        k += 1
    if len(ops) == 1:
        k, op = ops[0]
        return c[:k].rstrip() + ' ' + NEGATE[op] + ' ' + c[k + len(op):].lstrip()
    simple = re.compile(r'^[\w.\[\]>-]+(\([^()]*\))?$')
    if not ops and c.startswith('!') and simple.match(c[1:].strip()):
        return c[1:].strip()
    if not ops and simple.match(c):
        return '!' + c
    return '!(%s)' % c


def _arms(text, span):
    """if (c) {A} else {B} -> if (!c) {B} else {A}: which arm the original lays out first."""
    body = text[span[0]:span[1]]
    for m in re.finditer(r'\bif\s*\(', body):
        p = m.end() - 1
        q = _close(body, p)
        if q is None:
            continue
        a0 = q
        while a0 < len(body) and body[a0].isspace():
            a0 += 1
        if a0 >= len(body) or body[a0] != '{':
            continue
        a1 = _close(body, a0)
        if a1 is None:
            continue
        e = re.compile(r'\s*else\s*\{').match(body, a1)
        if not e:
            continue
        b0 = e.end() - 1
        b1 = _close(body, b0)
        if b1 is None:
            continue
        cond = body[p + 1:q - 1]
        new = 'if (%s)%s{%s}%s{%s}' % (negate(cond), body[q:a0], body[b0 + 1:b1 - 1], body[a1:b0],
                                         body[a0 + 1:a1 - 1])
        s, t = span[0] + m.start(), span[0] + b1
        yield 'arms %s' % _short(cond), text[:s] + new + text[t:]


def _chain(body, i):
    """The if/else-if chain whose `if` keyword starts at body[i]: ([(cond_start, cond_end, block_start,
    block_end)], else_block or None), braces included in the blocks; None when it is not all braced."""
    arms, k = [], i
    while True:
        m = re.compile(r'if\s*\(').match(body, k)
        if not m:
            return None
        p = m.end() - 1
        q = _close(body, p)
        if q is None:
            return None
        a0 = q
        while a0 < len(body) and body[a0].isspace():
            a0 += 1
        if a0 >= len(body) or body[a0] != '{':
            return None
        a1 = _close(body, a0)
        if a1 is None:
            return None
        arms.append((p + 1, q - 1, a0, a1))
        e = re.compile(r'\s*else\s*').match(body, a1)
        if not e:
            return arms, None
        if body.startswith('if', e.end()) and not (body[e.end() + 2:e.end() + 3].isalnum()
                                                    or body[e.end() + 2:e.end() + 3] == '_'):
            k = e.end()
            continue
        if e.end() < len(body) and body[e.end()] == '{':
            b1 = _close(body, e.end())
            return (arms, (e.end(), b1)) if b1 else None
        return None


def _flat(s):
    return ' '.join(s.split())


EQ_CONST = re.compile(r'^\s*([\w.\[\]>-]+?)\s*==\s*([\w:]+|-?\d+)\s*$')


def _or_operand(c):
    """A condition as an operand of `||`: parenthesised only where `||` would bind it differently."""
    c = c.strip()
    depth = 0
    for k, ch in enumerate(c):
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        elif depth == 0 and (ch in '?,' or (ch == '=' and c[k - 1:k] not in ('=', '!', '<', '>')
                                            and c[k + 1:k + 2] != '=')):
            return '(%s)' % c
    return c


def _orjoin(text, span):
    """Two chain arms with identical bodies -> one `||` arm (see the module doc for when)."""
    body = text[span[0]:span[1]]
    for m in re.finditer(r'\bif\s*\(', body):
        if re.search(r'\belse\s*$', body[:m.start()]):
            continue                                   # inside a chain; handled from its first `if`
        ch = _chain(body, m.start())
        if not ch or len(ch[0]) < 2:
            continue
        arms = ch[0]
        conds = [body[a:b] for a, b, _x, _y in arms]
        blocks = [_flat(body[x:y]) for _a, _b, x, y in arms]
        eq = [EQ_CONST.match(c) for c in conds]
        for i in range(len(arms)):
            for j in range(i + 1, len(arms)):
                if blocks[i] != blocks[j]:
                    continue
                mark = ''
                if j > i + 1:
                    # moving cj ahead of the arms in between is only safe when no value can satisfy two
                    # of the tests: one side-effect-free X against distinct constants
                    run = eq[i:j + 1]
                    if not all(run) or '(' in run[0].group(1):
                        continue
                    values = [r.group(2) for r in run]
                    if len(set(r.group(1) for r in run)) != 1 or len(set(values)) != len(values):
                        continue
                    if not all(re.match(r'^-?\d+$|^[A-Z][A-Z0-9_]*$|::', v) for v in values):
                        continue
                    if not all(re.match(r'^-?\d+$', v) for v in values):
                        mark = '?'                     # named constants: two enumerators may share a value
                # j's arm goes away; i's condition becomes `ci || cj`
                ja = arms[j]
                prev_end = arms[j - 1][3]
                joined = '%s || %s' % (_or_operand(conds[i]), _or_operand(conds[j]))
                new = body[:arms[i][0]] + joined + body[arms[i][1]:prev_end] + body[ja[3]:]
                s, t = span[0], span[1]
                yield 'orjoin%s %s' % (mark, _short(joined)), text[:s] + new + text[t:]


def _top_or(cond):
    """The top-level operands of `a || b || ...`, or None."""
    c = cond.strip()
    while c.startswith('(') and _close(c, 0) == len(c):
        c = c[1:-1].strip()
    parts, depth, last, k = [], 0, 0, 0
    while k < len(c):
        ch = c[k]
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        elif depth == 0 and ch == '?':
            return None
        elif depth == 0 and c.startswith('||', k):
            parts.append(c[last:k].strip())
            k += 2
            last = k
            continue
        k += 1
    parts.append(c[last:].strip())
    return parts if len(parts) > 1 else None


def _orsplit(text, span):
    """`if (a || b) {A}` -> `if (a) {A} else if (b) {A}`; one variant per split point."""
    body = text[span[0]:span[1]]
    for m in re.finditer(r'\bif\s*\(', body):
        p = m.end() - 1
        q = _close(body, p)
        if q is None:
            continue
        a0 = q
        while a0 < len(body) and body[a0].isspace():
            a0 += 1
        if a0 >= len(body) or body[a0] != '{':
            continue
        a1 = _close(body, a0)
        if a1 is None:
            continue
        parts = _top_or(body[p + 1:q - 1])
        if not parts:
            continue
        block = body[a0:a1]
        for cut in range(1, len(parts)):
            first, second = ' || '.join(parts[:cut]), ' || '.join(parts[cut:])
            new = 'if (%s) %s else if (%s) %s' % (first, block, second, block)
            s, t = span[0] + m.start(), span[0] + a1
            yield 'orsplit %s | %s' % (_short(first, 20), _short(second, 20)), text[:s] + new + text[t:]


def _short(s, n=40):
    s = ' '.join(s.split())
    return s if len(s) <= n else s[:n - 3] + '...'


def variants(text, name, kinds=None):
    """[(label, new_text)] for every applicable transformation of NAME's body, de-duplicated."""
    span = function_span(text, name)
    sts = statements(text[span[0]:span[1]], span[0])
    counter = [0]
    gens = {
        'swap': lambda: _swap(text, sts),
        'hoist': lambda: _hoist(text, sts, span),
        'cache': lambda: _cache(text, sts, counter),
        'inline': lambda: _inline(text, sts, span),
        'commute': lambda: _commute(text, span),
        'bound': lambda: _bound(text, span),
        'widen': lambda: _widen(text, sts),
        'arms': lambda: _arms(text, span),
        'orjoin': lambda: _orjoin(text, span),
        'orsplit': lambda: _orsplit(text, span),
    }
    out, seen = [], {text}
    for kind, gen in gens.items():
        if kinds and kind not in kinds:
            continue
        for label, new in gen():
            if new not in seen:
                seen.add(new)
                out.append((label, new))
    return out
