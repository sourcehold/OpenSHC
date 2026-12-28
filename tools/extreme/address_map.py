"""
Maps the addresses of Stronghold Crusader.exe to those of Stronghold_Crusader_Extreme.exe.

Extreme is the same build of the game, linked a little later, with a higher unit limit and some extra features: most
functions are there with the same instructions, only at another address and with other addresses in them.

Functions: each function of the original (from ExportSymbols.java) is looked for in Extreme, nearest to the shift of
the function before it first. Instructions are compared with capstone: the opcode bytes have to be equal, while
displacements, immediates and branch targets may differ. A function is

  identical   when all its bytes are equal,
  addresses   when only absolute addresses and call/jump targets differ,
  constants   when other immediates or displacements differ as well (a limit, a struct size or a field offset),
  called      when it differs in more than that, but a matched function calls it at that address in Extreme,
  position    when it differs in more than that, but it is the one function of Extreme between the functions
              around it (needs --extreme-symbols),
  moved       when it has the same instructions at one other place of Extreme, away from the functions around it,
  similar     when it was not found otherwise, but its opcodes are mostly those of one unmatched entry point of
              Extreme nearby (a call target or a pointer to code): the function changed,
  between     (an entry point of the runtime library) when the functions on both sides have the same shift,
  referenced  when it was found by hand, through its references: the call at the same place of a matched caller, or
              the same entry of a table of functions (REFERENCED), or a global's place (REFERENCED_DATA),
  missing     when it was not found.

A small function can have the same bytes as one elsewhere, so each match is checked against the calls from the
other matched functions and against the order of the functions, which the link kept: a match that breaks either is
replaced by the one that fits, if there is one. An address inside a function (an entry point in the runtime library)
takes the shift of that function.

Data: the absolute addresses that differ in the matched functions pair data addresses of the original with those of
Extreme. A global takes the shift of the references to its own address, or else of the nearest reference into it.
Initialised data (strings, constants, vtables) is checked by comparing its bytes, and a string that is not at the
mapped address is looked for in Extreme. The addresses mapped are those of the markers in the source and of the named
data in Ghidra.

usage: address_map.py --symbols original.tsv [--extreme-symbols extreme.tsv] --output map.tsv
"""
import argparse
import bisect
import collections
import difflib
import pathlib
import re
import struct
import sys

import capstone
from capstone import x86

ROOT = pathlib.Path(__file__).resolve().parents[2]
BASE = 0x400000
MARKER = re.compile(r"^\s*// (FUNCTION|LIBRARY|SYNTHETIC|STUB|TEMPLATE|GLOBAL|STRING|VTABLE|LINE): STRONGHOLDCRUSADER "
                    r"(0x[0-9A-Fa-f]+)", re.M)
CODE_KINDS = {"FUNCTION", "LIBRARY", "SYNTHETIC", "STUB", "TEMPLATE"}
# Changed functions the search does not find, found through their references instead: original -> Extreme
REFERENCED = {
    0x00418F70: 0x00419770,  # UpdateCessPitBeehivePondOrBearCave: the building update table
    0x00424F50: 0x00424F60,  # MenuItemRenderFunction_MainMenu_Main: the main menu's items
    0x004271E0: 0x0042F170,  # MenuView_General_DoEveryFrame_FirstGfxCentered: the menu view constructors
    0x00431A90: 0x00431B40,  # MenuView_BuildMenu_Prepare: Constructor_MenuView_BuildMenu
    0x00472750: 0x00472930,  # basic_streambuf<char>::virt_meth_0x472750: the vtables
    0x00482280: 0x004823B0,  # _REMOVED_COMMAND1_: the command table
    0x00486C40: 0x00486D00,  # commitSkirmishSettings: LaunchSkirmishGame
}
# Globals whose contents changed, so that their bytes do not show where they are: original -> Extreme. The data
# before DAT_SpeechDefinedData stays where it was; DAT_RenderingDefinedData has five more menu items at its end.
REFERENCED_DATA = {
    0x005B6000: 0x005B6000,  # PTR_005b6000
    0x005B6004: 0x005B6004,  # DAT_EntityDefinedData
    0x005B7968: 0x005B7968,  # PTR_005b7968
    0x005B7970: 0x005B7970,  # PTR_005b7970
    0x005B7974: 0x005B7974,  # DAT_BuildingDefinedData
    0x005C2A68: 0x005C2A68,  # PTR_005c2a68
    0x005C2A6C: 0x005C2A6C,  # DAT_StartGold
    0x005C2A78: 0x005C2A78,  # DAT_RenderingDefinedData
    0x0059EBAC: 0x0059EBAC,  # pole_sketch.tgx, which no code reads
    0x005A0C90: 0x005A0C90,  # chimp00_null.tgx, which no code reads
}


class Image:
    def __init__(self, path: pathlib.Path):
        self.data = path.read_bytes()
        pe = struct.unpack_from("<I", self.data, 0x3C)[0]
        count = struct.unpack_from("<H", self.data, pe + 6)[0]
        optional = struct.unpack_from("<H", self.data, pe + 20)[0]
        self.sections = []
        for i in range(count):
            s = pe + 24 + optional + i * 40
            name = self.data[s:s + 8].rstrip(b"\0").decode()
            vsize, va, rsize, raw = struct.unpack_from("<IIII", self.data, s + 8)
            self.sections.append((name, BASE + va, vsize, rsize, raw))
        self.end = max(va + vsize for _, va, vsize, _, _ in self.sections)

    def section(self, address):
        for s in self.sections:
            if s[1] <= address < s[1] + max(s[2], s[3]):
                return s
        return None

    def read(self, address, size):
        """The bytes at address, or None where the file has none (uninitialised data)"""
        s = self.section(address)
        if not s or address + size > s[1] + s[3]:
            return None
        o = s[4] + address - s[1]
        return self.data[o:o + size]

    def contains(self, value):
        return BASE <= value < self.end


def ranges_of(text):
    return [tuple(int(x, 16) for x in r.split("-")) for r in text.split(",")]


def read_symbols(path):
    """({entry: (body ranges, name)}, {data address: name}) from ExportSymbols.java"""
    bodies, data = {}, {}
    for line in pathlib.Path(path).read_text(encoding="utf-8").splitlines():
        if line.startswith("#"):
            continue
        kind, address, ranges, name = line.split("\t")
        if kind == "function":
            bodies[int(address, 16)] = (ranges_of(ranges), name)
        else:
            data[int(address, 16)] = name
    return bodies, data


class Comparer:
    def __init__(self, original: Image, extreme: Image):
        self.original, self.extreme = original, extreme
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.cache = {}

    def fields(self, start, end):
        """(instructions, skipped bytes) of the original's range: per instruction its address, size, and the
        displacement/immediate/relative fields as (offset in instruction, size, kind)"""
        key = (start, end)
        if key not in self.cache:
            code = self.original.read(start, end - start + 1) or b""
            out, address, skipped = [], start, 0
            while address <= end:
                insn = next(self.md.disasm(code[address - start:address - start + 16], address, 1), None)
                if insn is None:  # data in the body (a jump table): compare it as words
                    out.append((address, 1, [], True))
                    address += 1
                    skipped += 1
                    continue
                f = []
                relative = insn.group(capstone.CS_GRP_JUMP) or insn.group(capstone.CS_GRP_CALL)
                if insn.disp_size:
                    f.append((insn.disp_offset, insn.disp_size, "disp"))
                if insn.imm_size:
                    kind = "rel" if relative and any(op.type == x86.X86_OP_IMM for op in insn.operands) else "imm"
                    f.append((insn.imm_offset, insn.imm_size, kind))
                out.append((address, insn.size, f, False))
                address += insn.size
            self.cache[key] = out
        return self.cache[key]

    def compare(self, ranges, delta):
        """None if the function does not lie at its address + delta, else (kind, code pairs, data pairs, constants)"""
        code_pairs, data_pairs, constants, equal = [], [], [], True
        for start, end in ranges:
            o = self.original.read(start, end - start + 1)
            e = self.extreme.read(start + delta, end - start + 1)
            if o is None or e is None:
                return None
            if o == e:
                continue
            equal = False
            for address, size, f, is_data in self.fields(start, end):
                i = address - start
                if o[i:i + size] == e[i:i + size]:
                    continue
                if is_data:
                    return None
                mask = bytearray(size)
                for offset, length, kind in f:
                    mask[offset:offset + length] = b"\1" * length
                if any(not mask[k] and o[i + k] != e[i + k] for k in range(size)):
                    return None
                for offset, length, kind in f:
                    a, b = o[i + offset:i + offset + length], e[i + offset:i + offset + length]
                    if a == b:
                        continue
                    if kind == "rel":
                        fmt = {1: "<b", 2: "<h", 4: "<i"}[length]
                        to = address + size + struct.unpack(fmt, a)[0]
                        te = address + delta + size + struct.unpack(fmt, b)[0]
                        if length == 4:
                            code_pairs.append((to, te))
                        elif te - to != delta:
                            return None  # a short jump within the function to another place
                        continue
                    if length == 4:
                        va, vb = struct.unpack("<I", a)[0], struct.unpack("<I", b)[0]
                        if self.original.contains(va) and self.extreme.contains(vb):
                            data_pairs.append((va, vb))
                            continue
                        constants.append((address, va, vb))
                    else:
                        constants.append((address, int.from_bytes(a, "little"), int.from_bytes(b, "little")))
            # jump tables and other words in the body that the disassembly skipped are addresses of the function
        if equal:
            return "identical", [], [], []
        return ("constants" if constants else "addresses"), code_pairs, data_pairs, constants


def map_functions(bodies, ext_bodies, comparer, report):
    """{original entry: (extreme entry, kind, constants)} and the data pairs of the matched functions"""
    result, data_pairs, calls = {}, [], collections.defaultdict(collections.Counter)
    common = collections.Counter()
    scanned = set()  # found far from where the functions around it went
    delta = 0
    for entry in sorted(bodies):
        ranges = bodies[entry][0]
        if not (0x401000 <= entry < 0x59E000):
            continue
        tried = [delta] + [d for d, _ in common.most_common(40) if d != delta]
        found = None
        for d in tried:
            r = comparer.compare(ranges, d)
            if r:
                found = (d, r)
                break
        if not found:
            for d in sorted(range(-0x1000, 0x2000), key=lambda d: abs(d - delta)):
                if d in tried:
                    continue
                r = comparer.compare(ranges, d)
                if r:
                    found = (d, r)
                    scanned.add(entry)
                    break
        if not found:
            continue
        delta, (kind, code_pairs, pairs, constants) = found
        common[delta] += 1
        result[entry] = (entry + delta, kind, constants)
        data_pairs += pairs
        # calls and jumps, and the addresses of functions the code takes (callbacks, vtables it stores)
        for to, te in code_pairs + [(va, vb) for va, vb in pairs if va in bodies]:
            calls[to][te] += 1
    def refit(entry, deltas):
        for d in deltas:
            r = comparer.compare(bodies[entry][0], d)
            if r:
                return entry + d, r[0], r[3]
        return None

    # the calls of the other functions outvote a match elsewhere
    for entry in sorted(result):
        votes = calls.get(entry)
        if votes:
            target, n = votes.most_common(1)[0]
            if target != result[entry][0] and n > votes[result[entry][0]]:
                result[entry] = refit(entry, [target - entry]) or (target, "called", [])
    # and the order of the link outvotes a match out of order
    for _ in range(3):
        order = sorted(result)
        for i, entry in enumerate(order):
            before = result[order[i - 1]][0] if i > 0 else 0
            after = result[order[i + 1]][0] if i + 1 < len(order) else 1 << 32
            if before < result[entry][0] < after:
                continue
            deltas = [result[order[k]][0] - order[k] for k in (i - 1, i + 1) if 0 <= k < len(order)]
            fit = refit(entry, [d for d in deltas if before < entry + d < after])
            if fit:
                result[entry] = fit
    # what matched functions call: the targets in Extreme of the functions that were not found
    for entry in sorted(set(bodies) - set(result)):
        if calls.get(entry):
            target, n = calls[entry].most_common(1)[0]
            if not ext_bodies or target in ext_bodies:
                result[entry] = (target, "called", [])
    # the one function of Extreme in the gap that the one missing function of the original left
    if ext_bodies:
        ext_starts = sorted(ext_bodies)
        order = sorted(result)
        code = sorted(e for e in bodies if 0x401000 <= e < 0x59E000)
        for entry in sorted(set(code) - set(result)):
            i = bisect.bisect_left(order, entry)
            if i == 0 or i == len(order):
                continue
            low, high = order[i - 1], order[i]
            if sum(1 for e in code[bisect.bisect_right(code, low):bisect.bisect_left(code, high)]) != 1:
                continue
            ext_low, ext_high = result[low][0], result[high][0]
            inside = ext_starts[bisect.bisect_right(ext_starts, ext_low):bisect.bisect_left(ext_starts, ext_high)]
            if len(inside) == 1:
                result[entry] = (inside[0], "position", [])
    # a small function found far away, that nothing confirms, is as likely a look-alike (the linker folds
    # identical functions, and keeps another copy in Extreme); so is one of two that went to the same address
    targets = collections.Counter(m[0] for m in result.values())
    order = sorted(result)
    for i, entry in enumerate(order):
        m = result[entry]
        confirmed = calls.get(entry, {}).get(m[0], 0) > 0
        size = sum(e - s + 1 for s, e in bodies[entry][0])
        around = {result[order[k]][0] - order[k] for k in (i - 1, i + 1) if 0 <= k < len(order)}
        far = entry in scanned and m[0] - entry not in around and m[1] != "called"
        if not confirmed and ((far and size < 32) or targets[m[0]] > 1):
            result[entry] = (m[0], "uncertain", m[2])
    find_moved_and_similar(bodies, result, comparer)
    report.append(f"function shifts: {', '.join(f'{d:+#x} x{n}' for d, n in common.most_common(10))}")
    return result, data_pairs, calls


def entries_of(image):
    """The entry points in the code of an image: the targets of its calls, and the 16-aligned code addresses in its
    words (virtual tables, callbacks)"""
    name, va, vsize, rsize, raw = next(s for s in image.sections if s[0] == ".text")
    text = image.read(va, vsize)
    entries = set()
    for i in range(len(text) - 5):
        if text[i] == 0xE8:
            target = va + i + 5 + struct.unpack_from("<i", text, i + 1)[0]
            if va <= target < va + vsize:
                entries.add(target)
    for name, start, size, rsize, raw in image.sections:
        blob = image.read(start, min(size, rsize)) or b""
        for i in range(0, len(blob) - 3, 4):
            value = struct.unpack_from("<I", blob, i)[0]
            if va <= value < va + vsize and value % 16 == 0:
                entries.add(value)
    return va, va + vsize, entries


def opcodes(md, image, start, size):
    code = image.read(start, size) or b""
    return [insn.mnemonic + (" " + insn.op_str.split(",")[0] if insn.op_str[:1] in "er" else "")
            for insn in md.disasm(code, start)]


def find_moved_and_similar(bodies, result, comparer):
    """Places the functions not found near their neighbours' shift: one with the same instructions at one other
    place in Extreme has moved, and one whose opcodes are mostly those of one unmatched entry point of Extreme nearby
    has changed there"""
    extreme = comparer.extreme
    start, end, entries = entries_of(extreme)
    used = {m[0] for m in result.values() if m[1] != "uncertain"}
    missing = [e for e in sorted(bodies)
               if 0x401000 <= e < 0x59E000 and (e not in result or result[e][1] == "uncertain")]
    for entry in missing:
        ranges = bodies[entry][0]
        first = comparer.original.read(entry, 3)
        hits = []
        for target in range(start, end, 16):
            if target not in used and extreme.read(target, 3) == first:
                r = comparer.compare(ranges, target - entry)
                if r:
                    hits.append((target, r))
        if len(hits) == 1:
            target, r = hits[0]
            result[entry] = (target, "moved", r[3])
            used.add(target)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    candidates = sorted(entries - used)
    for entry in missing:
        if entry in result and result[entry][1] != "uncertain":
            continue
        size = sum(e - s + 1 for s, e in bodies[entry][0])
        if size < 32:
            continue
        ops = opcodes(md, comparer.original, entry, size)
        scores = []
        for target in candidates[bisect.bisect_left(candidates, entry - 0x40000):
                                 bisect.bisect_right(candidates, entry + 0x40000)]:
            if target in used:
                continue
            other = opcodes(md, extreme, target, size + 0x40)[:len(ops) + 8]
            scores.append((difflib.SequenceMatcher(None, ops, other, autojunk=False).ratio(), target))
        scores.sort(reverse=True)
        if scores and scores[0][0] >= 0.8 and (len(scores) == 1 or scores[0][0] - scores[1][0] >= 0.1):
            result[entry] = (scores[0][1], "similar", [])
            used.add(scores[0][1])


def map_data(addresses, data_pairs, original, extreme, known_starts):
    """{original address: (extreme address, how)} for the data addresses"""
    by_value = collections.defaultdict(collections.Counter)
    for va, vb in data_pairs:
        by_value[va][vb - va] += 1
    values = sorted(by_value)
    starts = sorted(known_starts)
    result = {}
    for a in sorted(addresses):
        if a in by_value:
            d = by_value[a].most_common(1)[0][0]
            result[a] = (a + d, "referenced")
            continue
        # a reference into it: up to the next known start
        i = bisect.bisect_right(starts, a)
        end = starts[i] if i < len(starts) else a + 0x10000
        j = bisect.bisect_left(values, a)
        if j < len(values) and values[j] < end:
            d = by_value[values[j]].most_common(1)[0][0]
            result[a] = (a + d, "inside")
            continue
        # the references around it agree
        before = by_value[values[j - 1]].most_common(1)[0][0] if j > 0 else None
        after = by_value[values[j]].most_common(1)[0][0] if j < len(values) else None
        if before is not None and before == after:
            result[a] = (a + before, "between")
            continue
        result[a] = None
    # initialised data has to have the same bytes, apart from the addresses in it (up to 16, or the next global)
    for a, m in list(result.items()):
        if m is None:
            continue
        i = bisect.bisect_right(starts, a)
        size = max(4, min(16, (starts[i] - a) if i < len(starts) else 16) & ~3)
        o, e = original.read(a, size), extreme.read(m[0], size)
        if o is None or e is None:
            continue
        for k in range(0, size, 4):
            x, y = struct.unpack_from("<I", o, k)[0], struct.unpack_from("<I", e, k)[0]
            if x != y and not (original.contains(x) and extreme.contains(y)):
                # what the code refers to stays (its contents changed); a guess from around it goes
                result[a] = (m[0], m[1] + ",bytes-differ") if m[1] == "referenced" else None
                break
    return result


def string_at(image, address):
    b = image.read(address, 512) or b""
    return b.split(b"\0", 1)[0]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--original", default=ROOT / "_original/Stronghold Crusader.exe", type=pathlib.Path)
    p.add_argument("--extreme", default=ROOT / "_original/Stronghold_Crusader_Extreme.exe", type=pathlib.Path)
    p.add_argument("--symbols", required=True, help="ExportSymbols.java output for the original")
    p.add_argument("--extreme-symbols", help="ExportSymbols.java output for Extreme")
    p.add_argument("--source", default=ROOT / "src", type=pathlib.Path)
    p.add_argument("--output", required=True, type=pathlib.Path)
    args = p.parse_args()

    original, extreme = Image(args.original), Image(args.extreme)
    bodies, data_names = read_symbols(args.symbols)
    ext_bodies = read_symbols(args.extreme_symbols)[0] if args.extreme_symbols else {}
    report = []
    functions, data_pairs, _ = map_functions(bodies, ext_bodies, Comparer(original, extreme), report)
    for entry, address in REFERENCED.items():
        if entry not in functions or functions[entry][1] == "uncertain":
            functions[entry] = (address, "referenced", [])

    markers = collections.defaultdict(set)
    for path in args.source.rglob("*"):
        if path.suffix in (".cpp", ".hpp", ".h", ".c"):
            for kind, address in MARKER.findall(path.read_text(encoding="utf-8", errors="ignore")):
                markers[int(address, 16)].add(kind)
    data_addresses = {a for a, kinds in markers.items() if not kinds & CODE_KINDS} | set(data_names)
    data = map_data(data_addresses, data_pairs, original, extreme, set(markers) | set(bodies) | set(data_names))
    for a, address in REFERENCED_DATA.items():
        if a in data_addresses and not data.get(a):
            data[a] = (address, "referenced")

    # strings: the same bytes at the mapped address, else the one place in Extreme that has them
    for a in sorted(a for a, kinds in markers.items() if "STRING" in kinds):
        s = string_at(original, a)
        m = data.get(a)
        if m and string_at(extreme, m[0]) == s:
            data[a] = (m[0], m[1].split(",")[0] + ",string")
            continue
        hits = [h.start() for h in re.finditer(re.escape(s + b"\0"), extreme.data)] if len(s) >= 4 else []
        found = [va + h - raw for h in hits
                 for name, va, vsize, rsize, raw in extreme.sections if raw <= h < raw + rsize]
        data[a] = (found[0], "string-search") if len(found) == 1 else None

    lines = ["# what\toriginal\textreme\tkind\tmarkers\tname"]
    names = {e: n for e, (_, n) in bodies.items()}
    counts = collections.Counter()
    # an address inside a function takes its shift
    starts = sorted(functions)
    for a in sorted(a for a, k in markers.items() if k & CODE_KINDS and a not in functions):
        i = bisect.bisect_right(starts, a)
        for entry in starts[max(0, i - 3):i][::-1]:
            if functions[entry][1] in ("identical", "addresses", "constants") and any(
                    s <= a <= e for s, e in bodies[entry][0]):
                functions[a] = (a + functions[entry][0] - entry, "inside", [])
                break
    # an entry point of the runtime library that no symbol names: the shift of the functions on both sides, when
    # they agree and the bytes there are the same apart from up to two addresses
    starts = sorted(a for a, m in functions.items() if m[1] in ("identical", "addresses"))
    for a in sorted(a for a, k in markers.items() if "LIBRARY" in k and a not in functions):
        i = bisect.bisect_right(starts, a)
        if 0 < i < len(starts):
            before, after = (functions[s][0] - s for s in (starts[i - 1], starts[i]))
            o, e = original.read(a, 24), extreme.read(a + before, 24)
            if before == after and o and e and sum(x != y for x, y in zip(o, e)) <= 8:
                functions[a] = (a + before, "between", [])
    for entry in sorted(set(bodies) | {a for a, k in markers.items() if k & CODE_KINDS}):
        m = functions.get(entry)
        kinds = ",".join(sorted(markers.get(entry, ()))) or "-"
        kind = m[1] if m else "missing"
        if entry in markers:
            counts[f"code markers {kind}"] += 1
        counts[f"functions {kind}"] += 1
        what = "function" if entry in bodies else "code"
        lines.append(f"{what}\t{entry:#010x}\t{m[0]:#010x}\t{kind}\t{kinds}\t{names.get(entry, '')}" if m else
                     f"{what}\t{entry:#010x}\t-\tmissing\t{kinds}\t{names.get(entry, '')}")
    for a in sorted(data_addresses):
        m = data.get(a)
        kinds = ",".join(sorted(markers.get(a, ()))) or "-"
        kind = m[1] if m else "missing"
        counts[f"data {'markers' if a in markers else 'labels'} {kind.split(',')[-1]}"] += 1
        name = data_names.get(a, "")
        lines.append(f"data\t{a:#010x}\t{m[0]:#010x}\t{kind}\t{kinds}\t{name}" if m else
                     f"data\t{a:#010x}\t-\tmissing\t{kinds}\t{name}")
    args.output.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    for line in report:
        print(line)
    for k, v in sorted(counts.items()):
        print(f"{k}: {v}")


if __name__ == "__main__":
    sys.exit(main())
