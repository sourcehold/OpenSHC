"""
Writes cmake/extreme/data-order.txt, the /ORDER file of the Extreme preset, from cmake/data-order.txt.

cmake/data-order.txt lists the game's data in the original's address order, by decorated name. Extreme has the same
data, mostly at other addresses and in places in another order, and some of its own. This script takes each name's
address in the original from the map file of a build of the Original preset (whose data lies where the original's
does), maps it to Extreme with tools/extreme/address-map.tsv, and sorts the names by their Extreme address:

  - a name the map has a row for takes that row's address,
  - initialised data (strings, constants, tables) is looked for in Extreme near the address its neighbours give, by
    its bytes, and else takes the shift of the nearest row below it,
  - uninitialised data takes the shift of the nearest row below it.

Globals only Extreme has are added at the address of their STRONGHOLDCRUSADEREXTREME GLOBAL marker, by the decorated
name a build of the Extreme preset gives them (--extreme-map). The comment lines of the original's file stay with the
name after them.

usage: make_data_order.py --original-map build-Original/EXE/OpenSHC.map [--extreme-map build-Extreme/EXE/OpenSHC.map]
"""
import argparse
import bisect
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from address_map import Image  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parents[2]
PUBLIC = re.compile(r"^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s")
GLOBAL_MARKER = re.compile(r"^\s*// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x([0-9A-Fa-f]+)\s*$")
ORIGINAL_MARKER = re.compile(r"^\s*// GLOBAL: STRONGHOLDCRUSADER 0x")
# The data of the original that Extreme does not have: the long-named lobby settings that VersionUpgradeOldSection1124
# reads, which Extreme compiles but never calls
ORIGINAL_ONLY = {
    "?DAT_SkirmishLobbySetupStructureLongMapName@OpenSHC@@3USkirmishLobbySetupStructureLongName@Skirmish@Game@1@A",
}
DECLARATION = re.compile(r"\b(\w+)\s*(\[[^\]]*\])*\s*;")


def read_map(path):
    """{decorated name: address} of the publics of a linker map"""
    names = {}
    for line in pathlib.Path(path).read_text(encoding="utf-8", errors="replace").splitlines():
        m = PUBLIC.match(line)
        if m:
            names.setdefault(m.group(1), int(m.group(2), 16))
    return names


def map_name(name):
    """The name as the map file writes it: data-order.txt drops the leading underscore of C names"""
    return name if name[0] in "?@" else "_" + name


def read_pairs():
    pairs = {}
    for line in (ROOT / "tools/extreme/address-map.tsv").read_text(encoding="utf-8").splitlines():
        c = line.split("\t")
        if len(c) > 3 and c[0] == "data" and c[2].startswith("0x"):
            pairs[int(c[1], 16)] = int(c[2], 16)
    return pairs


def extreme_only_globals(names):
    """[(Extreme address, decorated name)] of the globals with only an Extreme GLOBAL marker"""
    found = []
    for path in (ROOT / "src").rglob("*.hpp"):
        lines = path.read_text(encoding="utf-8", errors="ignore").splitlines()
        for i, line in enumerate(lines):
            m = GLOBAL_MARKER.match(line)
            if not m or (i + 1 < len(lines) and ORIGINAL_MARKER.match(lines[i + 1])) or (
                    i > 0 and ORIGINAL_MARKER.match(lines[i - 1])):
                continue
            for following in lines[i + 1:i + 8]:
                d = None if following.lstrip().startswith("//") else DECLARATION.search(following)
                if d:
                    ident = d.group(1)
                    hits = [n for n in names if n.startswith("?" + ident + "@")]
                    if len(hits) == 1:
                        found.append((int(m.group(1), 16), hits[0]))
                    else:
                        print(f"no single decorated name for {ident} ({path}): {hits}", file=sys.stderr)
                    break
    return found


def literal_bytes(name, build, address):
    """The bytes of a string literal or floating-point constant of the build, by its decorated name"""
    if name.startswith("__real@"):
        return build.read(address, len(name) // 2 - 3)
    data = build.read(address, 0x1000) or b""
    if name.startswith("??_C@_1"):  # wide: up to the first aligned 0x0000
        end = next(k for k in range(0, len(data) - 1, 2) if data[k:k + 2] == b"\0\0")
        return data[:end + 2]
    return data[:data.index(b"\0") + 1]


def extreme_only_literals(names, build, extreme, known):
    """[(Extreme address, decorated name)] of the string literals and floating-point constants that only the Extreme
    code uses: their bytes in Extreme's .rdata, at an address aligned like the build's, where they occur only once"""
    found = []
    rdata = next(s for s in extreme.sections if s[0] == ".rdata")
    text = extreme.read(rdata[1], rdata[3])
    for name, address in sorted(names.items(), key=lambda x: x[1]):
        if name in known or not (name.startswith("??_C@") or name.startswith("__real@")):
            continue
        data = literal_bytes(name, build, address)
        align = 8 if name.startswith("__real@") and len(data) == 8 else 4 if address % 4 == 0 else 1
        hits, k = [], text.find(data) if data else -1
        while k >= 0:
            if (rdata[1] + k) % align == 0:
                hits.append(k)
            k = text.find(data, k + 1)
        if len(hits) == 1:
            found.append((rdata[1] + hits[0], name))
        else:
            print(f"{name}: {len(hits)} places in Extreme's .rdata", file=sys.stderr)
    return found


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--original-map", required=True)
    p.add_argument("--extreme-map")
    p.add_argument("--original", default=ROOT / "_original/Stronghold Crusader.exe", type=pathlib.Path)
    p.add_argument("--extreme", default=ROOT / "_original/Stronghold_Crusader_Extreme.exe", type=pathlib.Path)
    p.add_argument("--input", default=ROOT / "cmake/data-order.txt", type=pathlib.Path)
    p.add_argument("--output", default=ROOT / "cmake/extreme/data-order.txt", type=pathlib.Path)
    args = p.parse_args()

    original, extreme = Image(args.original), Image(args.extreme)
    addresses = read_map(args.original_map)
    pairs = read_pairs()
    keys = sorted(pairs)

    # the names in the original's order, each with the comment lines before it
    entries, comments, header = [], [], []
    for line in args.input.read_text(encoding="utf-8").splitlines():
        if line.startswith(";") or not line.strip():
            comments.append(line)
            continue
        if not entries and not header:
            header, comments = comments, []
        entries.append((line, comments))
        comments = []
    trailer = comments

    missing = []
    for k, (name, before) in enumerate(entries):
        a = addresses.get(map_name(name))
        if a is None:
            missing.append(name)
    if missing:
        print(f"{len(missing)} names are not in the original's map, e.g. {missing[:5]}", file=sys.stderr)

    placed = []
    sizes = sorted(set(addresses.values()))
    stats = {"row": 0, "bytes": 0, "shift": 0, "kept": 0}
    previous = None
    for index, (name, before) in enumerate(entries):
        a = addresses.get(map_name(name))
        if a is None:
            # unknown: right after the name before it
            placed.append(((previous or 0), index, name, before))
            stats["kept"] += 1
            continue
        if a in pairs:
            e = pairs[a]
            stats["row"] += 1
        else:
            i = bisect.bisect_right(keys, a) - 1
            shift = pairs[keys[i]] - keys[i] if i >= 0 else 0
            e = a + shift
            j = bisect.bisect_right(sizes, a)
            size = min((sizes[j] - a) if j < len(sizes) else 16, 64)
            data = original.read(a, size)
            if data and data.strip(b"\0") and extreme.read(e, size) != data:
                s = extreme.section(e)
                window = extreme.read(max(s[1], e - 0x2000), 0x4000) if s else None
                hit = window.find(data) if window else -1
                if hit >= 0 and window.find(data, hit + 1) < 0:
                    e = max(s[1], e - 0x2000) + hit
                    stats["bytes"] += 1
                else:
                    stats["shift"] += 1
            else:
                stats["shift"] += 1
        previous = e
        placed.append((e, index, name, before))

    if args.extreme_map:
        extreme_names = read_map(args.extreme_map)
        for e, name in extreme_only_globals(extreme_names):
            placed.append((e, len(entries), name, []))
            stats["extreme only"] = stats.get("extreme only", 0) + 1
        # the map's exe, for the bytes of the literals only Extreme's code has
        build = Image(pathlib.Path(args.extreme_map).with_suffix(".exe"))
        # the runtime's literals are in the original's map too, and the linker places them without the order file
        known = set(addresses)
        for e, name in extreme_only_literals(extreme_names, build, extreme, known):
            placed.append((e, len(entries), name[1:] if name.startswith("__real@") else name, []))
            stats["extreme only"] = stats.get("extreme only", 0) + 1

    # Extreme does not have these, and its code does not use them: without a line here the linker drops them
    placed = [x for x in placed if x[2] not in ORIGINAL_ONLY]
    placed.sort(key=lambda x: (x[0], x[1]))
    out = list(header)
    for e, _, name, before in placed:
        out.extend(before)
        out.append(name)
    out.extend(trailer)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    moved = sum(1 for k, x in enumerate(placed) if x[1] != k)
    print(f"wrote {len(placed)} names to {args.output}: {stats}, {moved} not in the original's order")


if __name__ == "__main__":
    main()
