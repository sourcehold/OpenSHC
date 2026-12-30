"""Find functions whose blocks sit in a different order than the original's.

usage: block_order.py [NAME-SUBSTRING ...] [--min N] [--max-raw R] [--all]

A function whose code is right but laid out differently shows up in reccmp's diff as a run of
original-only instructions in one place and the same run, as ours-only, in another. A register or
slot difference shows up as a -/+ pair in the *same* place. This tells the two apart:

1. Both sides of the diff are reduced to a canonical form with register names, relative branch
   displacements and esp/ebp offsets folded (reccmp already names data and calls the same way on
   both sides), and aligned with difflib. Register-only differences then align and drop out.
2. Every unaligned original segment is compared with every unaligned ours segment from a different
   place in the alignment. A common run of at least `--min` instructions (default 4), not made only
   of `push`/`pop`/`ret`/`jmp`, is a block that moved.

For each function it prints the moved runs: their size, where they start in the original (the
original's address) and in ours (address and our source line), and the run itself. The source
line is reccmp's annotation, carried forward, so it points at the statement the block starts in.

The block-layout rules these differences come from are in tools/compiler-internals/msvc-backend.md,
"Block layout". reccmp's diff only holds the changed hunks plus context, and the original side is
clipped to our function's length, so a block moved past our end is missed; this is a detector for
picking functions, not a measurement.

--max-raw R skips functions at or above that reccmp score (default 1.0, i.e. every non-100 one);
--all prints every function, including those without a moved block.
"""

import difflib
import re
import sys

import common

REG = re.compile(r"\b(?:e?(?:ax|bx|cx|dx|si|di|bp|sp)|[abcd][lh])\b")
JUMP = re.compile(r"^(j\w+|call) (-?0x[0-9a-f]+)$")
STACK = re.compile(r"\[(esp|ebp)( [+-] 0x[0-9a-f]+)?(:\w+)?\]")
TRIVIAL = {"push", "pop", "ret", "jmp", "nop"}


def canon(text):
    s = common.instruction(text)
    s = STACK.sub("[S]", s)
    m = JUMP.match(s)
    if m:
        return m.group(1) + " L"
    s = re.sub(r"<OFFSET\d+>", "<T>", s)
    s = REG.sub("r", s)
    return re.sub(r"\br:\w+", "r", s)            # reccmp's names on our side: `ecx:this`


def sides(entry):
    """(original rows, our rows) as (address, canonical text, our source line)."""
    orig, ours, line = [], [], None
    for hunk in entry.get("diff") or []:
        for block in hunk[1]:
            for kind, rows in block.items():
                for row in rows:
                    if kind != "orig":
                        m = common.SOURCE_LINE_RE.search(row[1])
                        if m:
                            line = int(m.group(1))
                    if kind != "recomp":
                        orig.append((row[0], canon(row[1]), None))
                    if kind != "orig":
                        ours.append((row[2] if len(row) > 2 else row[0], canon(row[1]), line))
    return orig, ours


def moved_blocks(entry, minimum):
    orig, ours = sides(entry)
    a = [c for _x, c, _l in orig]
    b = [c for _x, c, _l in ours]
    ops = difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
    gaps_a = [(k, i1, i2) for k, (tag, i1, i2, _j1, _j2) in enumerate(ops) if tag != "equal" and i2 > i1]
    gaps_b = [(k, j1, j2) for k, (tag, _i1, _i2, j1, j2) in enumerate(ops) if tag != "equal" and j2 > j1]
    found, used_b = [], set()
    for ka, i1, i2 in gaps_a:
        best = None
        for kb, j1, j2 in gaps_b:
            if kb == ka:
                continue
            m = difflib.SequenceMatcher(None, a[i1:i2], b[j1:j2], autojunk=False).find_longest_match(
                0, i2 - i1, 0, j2 - j1)
            if m.size < minimum:
                continue
            run = a[i1 + m.a:i1 + m.a + m.size]
            if all(x.split()[0] in TRIVIAL for x in run):
                continue
            if (j1 + m.b) in used_b:
                continue
            if best is None or m.size > best[0]:
                best = (m.size, i1 + m.a, j1 + m.b, run)
        if best:
            used_b.add(best[2])
            size, ia, jb, run = best
            found.append((size, orig[ia][0], ours[jb][0], ours[jb][2], run))
    return found


def main():
    args = sys.argv[1:]
    minimum = int(args[args.index("--min") + 1]) if "--min" in args else 4
    max_raw = float(args[args.index("--max-raw") + 1]) if "--max-raw" in args else 1.0
    show_all = "--all" in args
    skip = set()
    for flag in ("--min", "--max-raw"):
        if flag in args:
            skip |= {args.index(flag), args.index(flag) + 1}
    wants = [a for k, a in enumerate(args) if k not in skip and not a.startswith("--")]
    byaddr = common.load_diff()
    rows = []
    for f, e, _addr in common.entries(byaddr):
        if e is None or float(e["matching"]) >= max_raw or not e.get("diff"):
            continue
        if wants and not any(w.lower() in e["name"].lower() or w.lower() in f.lower() for w in wants):
            continue
        blocks = moved_blocks(e, minimum)
        if blocks or show_all:
            rows.append((f, e, blocks))
    rows.sort(key=lambda r: -sum(b[0] for b in r[2]))
    for f, e, blocks in rows:
        print("### %s  %.1f%%  %s  moved: %d run(s), %d instructions"
              % (e["name"], float(e["matching"]) * 100, common.repo_relative(f), len(blocks), sum(b[0] for b in blocks)))
        for size, oa, ua, line, run in blocks:
            print("  %3d instr  original %s  ours %s (line %s): %s"
                  % (size, oa, ua, line, " | ".join(run[:6]) + (" | ..." if len(run) > 6 else "")))


if __name__ == "__main__":
    main()
