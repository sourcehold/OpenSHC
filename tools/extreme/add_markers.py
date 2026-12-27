"""
Puts a STRONGHOLDCRUSADEREXTREME marker above each STRONGHOLDCRUSADER marker in src whose address address_map.py
mapped, with the same kind and suffix (FOLDED, SYMBOL). Markers marked missing or uncertain in the map get none, and
an Extreme marker that is there already is brought up to date, so the script can run again after the map changes.

The Extreme marker goes above the original's so that the original's marker stays next to what it marks, which the
scripts in cmake/ and tools/ expect.

usage: add_markers.py [--map tools/extreme/address-map.tsv] [--source src] [--check]
"""
import argparse
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
TARGET = "STRONGHOLDCRUSADEREXTREME"
MARKER = re.compile(r"^([ \t]*)// ([A-Z]+): STRONGHOLDCRUSADER (0x[0-9A-Fa-f]+)(.*)$")
EXTREME = re.compile(r"^[ \t]*// [A-Z]+: " + TARGET + r" 0x[0-9A-Fa-f]+.*$")
UNMAPPED = {"missing", "uncertain"}


def read_map(path):
    mapping = {}
    for line in pathlib.Path(path).read_text(encoding="utf-8").splitlines():
        if line.startswith("#"):
            continue
        what, original, extreme, kind = line.split("\t")[:4]
        if extreme != "-" and kind not in UNMAPPED:
            mapping[int(original, 16)] = int(extreme, 16)
    return mapping


def rewrite(text, mapping):
    """(new text, markers written, markers without an Extreme address)"""
    newline = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(newline)
    out, written, unmapped = [], 0, 0
    for line in lines:
        m = MARKER.match(line)
        if m:
            if out and EXTREME.match(out[-1]):
                out.pop()
            address = mapping.get(int(m[3], 16))
            if address is None:
                unmapped += 1
            else:
                out.append(f"{m[1]}// {m[2]}: {TARGET} 0x{address:08X}{m[4]}")
                written += 1
        out.append(line)
    return newline.join(out), written, unmapped


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--map", default=ROOT / "tools/extreme/address-map.tsv", type=pathlib.Path)
    p.add_argument("--source", default=ROOT / "src", type=pathlib.Path)
    p.add_argument("--check", action="store_true", help="only report the files that would change")
    args = p.parse_args()
    mapping = read_map(args.map)
    files = written = unmapped = 0
    for path in sorted(args.source.rglob("*")):
        if path.suffix not in (".cpp", ".hpp", ".h", ".c") or not path.is_file():
            continue
        raw = path.read_bytes()
        bom = raw.startswith(b"\xef\xbb\xbf")
        text = raw[3 if bom else 0:].decode("utf-8")
        if "STRONGHOLDCRUSADER" not in text:
            continue
        new, w, u = rewrite(text, mapping)
        written += w
        unmapped += u
        if new != text:
            files += 1
            if args.check:
                print(path.relative_to(ROOT))
            else:
                path.write_bytes((b"\xef\xbb\xbf" if bom else b"") + new.encode("utf-8"))
    print(f"{'would change' if args.check else 'changed'} {files} files: {written} Extreme markers, "
          f"{unmapped} markers without an Extreme address")
    return 1 if args.check and files else 0


if __name__ == "__main__":
    sys.exit(main())
