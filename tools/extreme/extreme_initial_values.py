"""
Puts Crusader Extreme's initial values into the initializers of src/OpenSHC/Globals/NAME.cpp, where a build of the
Extreme preset does not have them.

The initializers hold the original's values, one top-level member a line or a few, each ending in a comment with the
member's name (tools/reimplementation-helper/batch/generate_initial_values.py writes them). This script compares each
top-level member of the global in a build of the Extreme preset with Extreme's, at the global's
address in Extreme (reccmp/functions-extreme.csv, or its STRONGHOLDCRUSADEREXTREME marker):

  - the bytes that are not pointers have to be the same: a value the source computes (a sizeof) is right already,
  - a pointer has to point at the same thing: the original's pointer and Extreme's are named the generator's way
    (functions by the reccmp reports, globals by their markers) and compared by name,
  - an array the header gives another length under #ifdef OPENSHC_EXTREME differs when the build has the other one.

A member that differs becomes

    #ifdef OPENSHC_EXTREME
        <Extreme's value>, // member
    #else
        <the file's text>
    #endif

in the file, Extreme's value emitted by the generator. Run clang-format on the written files afterwards.

usage (with the reccmp venv's Python, after a build of the Extreme preset and a reccmp run of each target):
  extreme_initial_values.py --build build-Extreme/EXE --original-report diff.json --extreme-report extreme.json NAME...
"""
import argparse
import json
import pathlib
import re
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/reimplementation-helper/batch"))
import generate_initial_values as giv  # noqa: E402
from reccmp.cvdump import Cvdump  # noqa: E402

GLOBALS_DIR = ROOT / "src/OpenSHC/Globals"
MARKERS = r"// GLOBAL: %s 0x([0-9A-Fa-f]+)\s*\n(?:// GLOBAL: \w+ 0x\w+\s*\n)*// (OpenSHC::\w+)"
ORIGINAL_MARKER = re.compile(MARKERS % "STRONGHOLDCRUSADER")
EXTREME_MARKER = re.compile(MARKERS % "STRONGHOLDCRUSADEREXTREME")
MEMBER_COMMENT = re.compile(r"// (\w+)\s*$")


def functions_of(report):
    return {int(e["address"], 16): e["name"] for e in json.loads(pathlib.Path(report).read_text())["data"]
            if e.get("type") == 1 and e.get("recomp")}


def globals_of(pattern):
    found = {}
    for header in GLOBALS_DIR.glob("*.hpp"):
        for m in pattern.finditer(header.read_text(encoding="utf-8")):
            found[int(m.group(1), 16)] = m.group(2)
    return found


def extreme_globals_of():
    """{address in Extreme: name}: the original's globals moved by reccmp/functions-extreme.csv, and those with a
    STRONGHOLDCRUSADEREXTREME marker"""
    lines = [l for l in (ROOT / "reccmp/functions-extreme.csv").read_text(encoding="utf-8").splitlines()
             if l.strip() and not l.startswith("#")]
    columns = lines[0].split("|")
    moved = {}
    for line in lines[1:]:
        row = dict(zip(columns, line.split("|")))
        moved[int(row["original"], 16)] = int(row["address"], 16)
    found = {moved[a]: n for a, n in globals_of(ORIGINAL_MARKER).items() if a in moved}
    found.update(globals_of(EXTREME_MARKER))
    return found


def header_lengths(type_name):
    """({member: Extreme's length}, {member: the original's length}) of the arrays sized by #ifdef OPENSHC_EXTREME"""
    text = (ROOT / "src" / (type_name.replace("::", "/") + ".hpp")).read_text(encoding="utf-8")
    extreme, original = {}, {}
    for m in re.finditer(r"#ifdef OPENSHC_EXTREME\n\s*[\w:]+ (\w+)\[(\d+)\];\n#else\n\s*[\w:]+ \1\[(\d+)\];", text):
        extreme[m.group(1)], original[m.group(1)] = int(m.group(2)), int(m.group(3))
    return extreme, original


class Layout:
    """The top-level members of a type with some arrays of other lengths: [(name, type, offset, size, length)]"""

    def __init__(self, types, key, lengths):
        self.members = []
        offset = 0
        for _, name, m_type in types.members(types.resolve(key)):
            size, length = types.sizeof(m_type), None
            if name in lengths:
                length = lengths[name]
                size = length * types.sizeof(types.get(types.resolve(m_type))["array_type"])
            self.members.append((name, m_type, offset, size, length))
            offset += size
        self.size = offset


def emit(generator, types, m_type, data, length, path):
    if length is None:
        return generator.emit(m_type, data, path)[0]
    element = types.get(types.resolve(m_type))["array_type"]
    e_size = types.sizeof(element)
    items = [generator.emit(element, data[i * e_size:(i + 1) * e_size], "%s[%d]" % (path, i)) for i in range(length)]
    while items and items[-1][1]:
        items.pop()
    return "{ " + ", ".join(x for x, _ in items) + " }" if items else generator.zero(m_type)


def pointer_offsets(types, m_type, length):
    if length is None:
        return types.pointer_offsets(m_type)
    element = types.get(types.resolve(m_type))["array_type"]
    e_size = types.sizeof(element)
    return [i * e_size + x for i in range(length) for x in types.pointer_offsets(element)]


def split_members(text):
    """(head, [lines of each member], tail) of an initializer file: a member's lines end with its comment"""
    lines = text.split("\n")
    start = next(i for i, l in enumerate(lines) if l.rstrip().endswith("= {"))
    end = next(i for i in range(len(lines) - 1, start, -1) if lines[i].startswith("};"))
    members, current = [], []
    for line in lines[start + 1:end]:
        current.append(line)
        if MEMBER_COMMENT.search(line) and not line.lstrip().startswith(("//", "#")):
            members.append(current)
            current = []
    assert not current, current
    return lines[:start + 1], members, lines[end:]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--build", required=True, type=pathlib.Path, help="the EXE folder of a build of the Extreme preset")
    p.add_argument("--original-report", required=True)
    p.add_argument("--extreme-report", required=True)
    p.add_argument("--dry-run", action="store_true")
    p.add_argument("names", nargs="+")
    args = p.parse_args()

    types = giv.Types(Cvdump(str(args.build / "OpenSHC.pdb")).globals().types().run())
    built = giv.Image(args.build / "OpenSHC.exe")
    original = giv.Image(ROOT / "_original/Stronghold Crusader.exe")
    extreme = giv.Image(ROOT / "_original/Stronghold_Crusader_Extreme.exe")
    original_globals, extreme_globals = globals_of(ORIGINAL_MARKER), extreme_globals_of()
    original_functions = functions_of(args.original_report)
    original_functions.update(giv.FUNCTION_OVERRIDES)
    extreme_functions = functions_of(args.extreme_report)
    rows = [l.split("\t") for l in (ROOT / "tools/extreme/address-map.tsv").read_text(encoding="utf-8").splitlines()]
    moved = {int(c[1], 16): int(c[2], 16) for c in rows if len(c) > 2 and c[2].startswith("0x")}
    for a, n in giv.FUNCTION_OVERRIDES.items():
        if a in moved:
            extreme_functions[moved[a]] = n
    g_original = giv.Generator(types, original, original_functions, original_globals)
    g_extreme = giv.Generator(types, extreme, extreme_functions, extreme_globals)

    for name in args.names:
        full = "OpenSHC::" + name
        entry = types.globals[full]
        key = entry.type
        extreme_lengths, original_lengths = header_lengths(types.get(types.resolve(key))["name"])
        ours, theirs, base = Layout(types, key, extreme_lengths), Layout(types, key, original_lengths), None
        built_offsets = {n: o for o, n, _ in types.members(types.resolve(key))}
        _, va, _, _, _ = built.sections[entry.section - 1]
        o_data = original.read(next(a for a, n in original_globals.items() if n == full), theirs.size)
        e_data = extreme.read(next(a for a, n in extreme_globals.items() if n == full), ours.size)
        b_data = built.read(va + entry.offset, types.sizeof(key))
        g_original.problems, g_extreme.problems = [], []
        differing = []
        for k, ((m, m_type, e_off, e_size, e_len), (_, _, o_off, o_size, o_len)) in enumerate(
                zip(ours.members, theirs.members)):
            b_off = built_offsets[m]
            b_size = types.sizeof(m_type)
            e = e_data[e_off:e_off + e_size]
            pointers = pointer_offsets(types, m_type, e_len)
            if b_size != e_size:
                differing.append(k)
                continue
            b = b_data[b_off:b_off + b_size]
            skip = bytearray(e_size)
            for x in pointers:
                skip[x:x + 4] = b"\1\1\1\1"
            if any(not skip[i] and b[i] != e[i] for i in range(e_size)):
                differing.append(k)
                continue
            o = o_data[o_off:o_off + o_size]
            for x in pointers:
                po, pe = struct.unpack_from("<I", o, x)[0], struct.unpack_from("<I", e, x)[0]
                if (po == 0) != (pe == 0) or (po and g_original.pointer(po, m) != g_extreme.pointer(pe, m)):
                    differing.append(k)
                    break
        problems = g_original.problems + g_extreme.problems
        if problems:
            print("%s: %d pointers unresolved, e.g. %s" % (name, len(problems), "; ".join(problems[:5])))
        print("%s: %d of %d members differ%s" % (name, len(differing), len(ours.members),
                                                 "".join(" " + ours.members[k][0] for k in differing[:12])))
        if args.dry_run or not differing:
            continue

        path = GLOBALS_DIR / ("%s.cpp" % name)
        raw = path.read_bytes().decode("utf-8")
        nl = "\r\n" if "\r\n" in raw else "\n"
        head, members, tail = split_members(raw.replace(nl, "\n"))
        for k in differing:
            m, m_type, e_off, e_size, e_len = ours.members[k]
            text = emit(g_extreme, types, m_type, e_data[e_off:e_off + e_size], e_len, "%s.%s" % (name, m))
            while k >= len(members):
                # the file leaves out the zeros at the end
                j = len(members)
                members.append(["    %s, // %s" % (giv.Generator.zero(g_original, theirs.members[j][1]),
                                                   theirs.members[j][0])])
            lines = members[k]
            if lines[0] == "#ifdef OPENSHC_EXTREME":
                lines = lines[lines.index("#else") + 1:-1]
            comment = MEMBER_COMMENT.search(lines[-1]).group(1)
            members[k] = ["#ifdef OPENSHC_EXTREME", "    %s, // %s" % (text, comment), "#else"] + lines + ["#endif"]
        out = head + [l for lines in members for l in lines] + tail
        path.write_bytes("\n".join(out).replace("\n", nl).encode("utf-8"))


if __name__ == "__main__":
    main()
