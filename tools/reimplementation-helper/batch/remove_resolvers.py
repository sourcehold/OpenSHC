"""Replace the function and struct resolvers with direct calls and plain globals.

Run from the repository root. Rewrites:
  * MACRO_CALL(X_Func::f)(args)              -> X::f(args)
  * MACRO_CALL_MEMBER(X_Func::m, p)(args)    -> p->m(args) / obj.m(args)
  * X_Func::f::get()                         -> &X::f
  * NAME::instance / NAME::ptr               -> NAME / &NAME (for every src/OpenSHC/Globals header)
  * Globals headers                          -> extern declarations
  * Global/Init instance definitions         -> plain definitions
  * *.func.hpp                               -> resolver blocks removed, includes kept

and writes src/OpenSHC/Globals/Globals.cpp, which defines the globals Global/Init does not. It converted the tree
once, when the resolvers were removed, and expects the tree as it was before that: kept for branches begun earlier,
which can apply its rewrites to their own code. After it, check for a class member that shares its name with a
global (the bare name now finds the member) and run clang-format over the changed files.
"""

import re
import sys
from pathlib import Path

ROOT = Path(".")
SRC = ROOT / "src"


def read(p):
    return p.read_bytes().decode("utf-8")


def write(p, t):
    p.write_bytes(t.encode("utf-8"))


# ------------------------------------------------------------------ lexing helpers

def skip_noncode(t, i):
    """If t[i] starts a comment/string/char literal, return index after it, else None."""
    if t.startswith("//", i):
        j = t.find("\n", i)
        return len(t) if j < 0 else j
    if t.startswith("/*", i):
        j = t.find("*/", i + 2)
        return len(t) if j < 0 else j + 2
    c = t[i]
    if c in "\"'":
        j = i + 1
        while j < len(t) and t[j] != c:
            j += 2 if t[j] == "\\" else 1
        return j + 1
    return None


def match_paren(t, i):
    """t[i] == '(' ; return index of matching ')'."""
    depth = 0
    j = i
    while j < len(t):
        k = skip_noncode(t, j)
        if k is not None:
            j = k
            continue
        c = t[j]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                return j
        j += 1
    raise ValueError("unbalanced")


def split_top_comma(s):
    depth = 0
    j = 0
    while j < len(s):
        k = skip_noncode(s, j)
        if k is not None:
            j = k
            continue
        c = s[j]
        if c in "([{<":
            depth += 1 if c != "<" else 0
        if c in "([{":
            pass
        if c in ")]}":
            depth -= 1
        if c == "," and depth == 0:
            return s[:j], s[j + 1:]
        j += 1
    raise ValueError("no comma in %r" % s)


def code_positions(t, pattern):
    """Yield matches of pattern that are not inside comments/strings."""
    i = 0
    out = []
    regex = re.compile(pattern)
    while True:
        m = regex.search(t, i)
        if not m:
            break
        out.append(m)
        i = m.end()
    # filter those inside comments/strings
    mask = noncode_mask(t)
    return [m for m in out if not mask_at(mask, m.start())]


def noncode_mask(t):
    spans = []
    j = 0
    while j < len(t):
        k = skip_noncode(t, j)
        if k is not None:
            spans.append((j, k))
            j = k
        else:
            j += 1
    return spans


def mask_at(spans, pos):
    lo, hi = 0, len(spans)
    while lo < hi:
        mid = (lo + hi) // 2
        if spans[mid][1] <= pos:
            lo = mid + 1
        else:
            hi = mid
    return lo < len(spans) and spans[lo][0] <= pos < spans[lo][1]


# ------------------------------------------------------------------ globals

GLOBAL_RE = re.compile(
    r"MACRO_STRUCT_RESOLVER\((?P<type>.*?),\s*(?:true|false),\s*Address::SHC_3BB0A8C1_0x(?P<addr>[0-9A-F]+)\)\s*(?P<name>\w+);",
    re.S)


def load_globals():
    globs = {}
    for h in sorted((SRC / "OpenSHC/Globals").glob("*.hpp")):
        t = read(h)
        m = GLOBAL_RE.search(t)
        if not m:
            print("no resolver in", h, file=sys.stderr)
            continue
        name = m.group("name")
        assert name == h.stem, (name, h)
        globs[name] = dict(path=h, type=re.sub(r"\s+", " ", m.group("type").strip()), addr=m.group("addr"),
                           constructed="ConstructedInstance" in t)
    return globs


def declarator(typ, name):
    """'int[7][3]', 'X' -> 'int X[7][3]'"""
    k = typ.find("[")
    if k < 0:
        return "%s %s" % (typ, name)
    return "%s %s%s" % (typ[:k].rstrip(), name, typ[k:].replace(" ", ""))


def rewrite_global_header(name, g):
    t = read(g["path"])
    # marker name line
    t = re.sub(r"(// GLOBAL: STRONGHOLDCRUSADER 0x[0-9A-F]+\n)// .*\n", r"\1// OpenSHC::%s\n" % name, t)
    m = GLOBAL_RE.search(t)
    t = t[:m.start()] + "extern %s;" % declarator(g["type"], name) + t[m.end():]
    t = re.sub(r"\nMACRO_STRUCT_INSTANCE\(Address::SHC_3BB0A8C1_0x[0-9A-F]+\);\n", "\n", t)
    t = re.sub(r"\n// Constructed with arguments in Global/Init; see StructResolver::ConstructedInstance\.\n"
               r"template <>\nstruct StructResolver::Instance<.*?\{\};\n", "\n", t, flags=re.S)
    assert "StructResolver" not in t and "MACRO_" not in t, g["path"]
    t = re.sub(r"\n{3,}", "\n\n", t).rstrip("\n") + "\n"
    write(g["path"], t)


def rewrite_global_uses(t, names_re):
    # NAME::ptr-> -> NAME.
    t = re.sub(r"\b(%s)::ptr\s*->" % names_re, r"\1.", t)
    # *NAME::ptr -> NAME   (only when * is unary: preceded by an operator/paren/start)
    t = re.sub(r"(^|[=(,;{}!&|?:+\-\s])\*\s*((?:OpenSHC::)?(?:%s))::ptr\b" % names_re, r"\1\2", t, flags=re.M)
    # NAME::ptr[ -> (&NAME)[
    t = re.sub(r"\b((?:OpenSHC::)?(?:%s))::ptr\s*\[" % names_re, r"(&\1)[", t)
    t = re.sub(r"\b((?:OpenSHC::)?(?:%s))::ptr\b" % names_re, r"&\1", t)
    t = re.sub(r"\b(%s)::instance\b" % names_re, r"\1", t)
    return t


# ------------------------------------------------------------------ calls

def simple_postfix(e):
    return re.fullmatch(r"(?:this|[A-Za-z_]\w*(?:::\w+)*)(?:\s*(?:\.|->)\s*\w+|\s*\[[^\[\]]*\])*", e) is not None


def object_access(p):
    p = p.strip()
    if p.startswith("&") and simple_postfix(p[1:].strip()):
        return p[1:].strip() + "."
    if simple_postfix(p):
        return p + "->"
    if p.startswith("(&") and p.endswith(")") and simple_postfix(p[2:-1].strip()):
        return p[2:-1].strip() + "."
    return "(" + p + ")->"


def strip_func(path):
    path = re.sub(r"\s+", "", path)
    m = re.fullmatch(r"((?:\w+::)*?)(\w+)_Func::(\w+)", path)
    if not m:
        raise ValueError("unexpected resolver path %r" % path)
    return m.group(1) + m.group(2) + "::" + m.group(3), m.group(3)


def enclosing_function(t, pos):
    """The function whose body contains pos, as written in its header (Class::name out of class, name inside one)."""
    name = None
    for m in re.finditer(r"((?:\w+::)*)\b(\w+)\s*\((?:[^;{}()]|\([^;{}()]*\))*\)\s*(?:const\s*)?\{", t[:pos]):
        if m.group(2) not in ("if", "for", "while", "switch", "catch"):
            name = m.group(1) + m.group(2)
    return name


def rewrite_calls(t):
    changed = True
    while changed:
        changed = False
        for m in code_positions(t, r"\bMACRO_CALL(_MEMBER)?\s*\("):
            open_ = m.end() - 1
            close = match_paren(t, open_)
            inner = t[open_ + 1:close]
            if m.group(1):
                fpath, obj = split_top_comma(inner)
                qualified, member = strip_func(fpath)
                if obj.strip() == "this" and enclosing_function(t, m.start()) == member:
                    # a member defined in a derived helper's class body, forwarding to the base member of the same
                    # name: this->m would call the helper itself (Class::m out of class is a real recursion)
                    repl = qualified
                else:
                    repl = object_access(obj) + member
            else:
                repl, _ = strip_func(inner)
            # MACRO_CALL(...) is wrapped in parens by the macro, the call args follow directly
            t = t[:m.start()] + repl + t[close + 1:]
            changed = True
            break
    # X_Func::f::get() -> &X::f
    t = re.sub(r"\b((?:\w+::\s*)*?)(\w+)_Func::\s*(\w+)::\s*get\(\)",
               lambda m: "&" + re.sub(r"\s+", "", m.group(1)) + m.group(2) + "::" + m.group(3), t)
    return t


# ------------------------------------------------------------------ func.hpp

def strip_func_header(t):
    while True:
        m = re.search(r"namespace\s+\w+_Func\s*\{", t)
        if not m:
            break
        close = match_brace(t, m.end() - 1)
        end = close + 1
        tail = re.match(r"[ \t]*//\s*namespace\s+\w+_Func[^\n]*", t[end:])
        if tail:
            end += tail.end()
        t = t[:m.start()] + t[end:]
    # remove now-empty namespaces
    empty = re.compile(r"namespace\s+\w+\s*\{\s*\}[ \t]*(//\s*namespace\s+\w+)?[ \t]*\n?")
    while empty.search(t):
        t = empty.sub("", t)
    t = re.sub(r"\n{3,}", "\n\n", t).rstrip("\n") + "\n"
    return t


def match_brace(t, i):
    depth = 0
    j = i
    while j < len(t):
        k = skip_noncode(t, j)
        if k is not None:
            j = k
            continue
        if t[j] == "{":
            depth += 1
        elif t[j] == "}":
            depth -= 1
            if depth == 0:
                return j
        j += 1
    raise ValueError("unbalanced brace")


# ------------------------------------------------------------------ main

def main():
    globs = load_globals()
    by_addr = {int(g["addr"], 16): n for n, g in globs.items()}
    names_re = "|".join(sorted(globs, key=len, reverse=True))

    files = [p for p in SRC.rglob("*") if p.is_file() and p.suffix in (".cpp", ".hpp", ".h")
             and "precomp" not in p.parts and "core" not in p.parts and p.parent.name != "Globals"
             and not p.name.endswith(".func.hpp")]

    for p in files:
        t0 = read(p)
        t = t0
        if "Global" in p.parts and "Init" in p.parts:
            t = rewrite_init(t, by_addr, globs)
        t = rewrite_global_uses(t, names_re)
        if "MACRO_CALL" in t or "_Func::" in t:
            t = rewrite_calls(t)
        if t != t0:
            write(p, t)

    defined = set()
    for p in (SRC / "OpenSHC/Global/Init").glob("*.cpp"):
        for line in read(p).splitlines():
            m = re.match(r"(?:[\w:]+(?:\s*\[[^\]]*\])*)\s+OpenSHC::(\w+)\b", line)
            if m and m.group(1) in globs:
                defined.add(m.group(1))
    write_globals_cpp(globs, defined)

    for n, g in globs.items():
        rewrite_global_header(n, g)

    for p in SRC.rglob("*.func.hpp"):
        write(p, strip_func_header(read(p)))


def qualified_type(g):
    """The global's type with its base name qualified through the header's using-declarations."""
    t = read(g["path"])
    usings = dict((m.group(2), m.group(1) + m.group(2))
                  for m in re.finditer(r"^using\s+((?:\w+::)+)(\w+);", t, re.M))
    m = re.match(r"(\w+)(.*)", g["type"])
    return usings.get(m.group(1), m.group(1)) + m.group(2)


def write_globals_cpp(globs, defined):
    rest = sorted((int(g["addr"], 16), n) for n, g in globs.items() if n not in defined)
    lines = [
        "// Defines every global of src/OpenSHC/Globals that is not built with constructor arguments in Global/Init,",
        "// in the original's address order. Each header declares its global and carries its GLOBAL marker.",
        "",
    ]
    lines += ['#include "OpenSHC/Globals/%s.hpp"' % n for _, n in sorted(rest, key=lambda x: x[1])]
    lines += ["", "namespace OpenSHC {", ""]
    lines += ["%s;" % declarator(qualified_type(globs[n]), n) for _, n in rest]
    lines += ["", "} // namespace OpenSHC", ""]
    write(SRC / "OpenSHC/Globals/Globals.cpp", "\n".join(lines))


INIT_DEF_RE = re.compile(
    r"template(?:\s*<>)?\s*(?P<type>[\w:]+(?:\s*\[[^\]]*\])*)\s*StructResolver::(?:Constructed)?Instance<\s*(?P<targ>[^,]+?)\s*,\s*Address::SHC_3BB0A8C1_0x(?P<addr>[0-9A-F]+)\s*>::instance",
    re.S)


def rewrite_init(t, by_addr, globs):
    def repl(m):
        name = by_addr[int(m.group("addr"), 16)]
        return "%s OpenSHC::%s" % (m.group("type"), name)
    t = INIT_DEF_RE.sub(repl, t)
    # synthetic names
    def syn(m):
        addr = int(m.group(2))
        name = by_addr[addr]
        return "OpenSHC::`%s for '%s''" % (m.group(1), name)
    t = re.sub(r"`(dynamic initializer|dynamic atexit destructor) for 'StructResolver::(?:Constructed)?Instance<[^,]+,(\d+)>::instance''", syn, t)
    return t


if __name__ == "__main__":
    main()
