"""Score several source styles of one function with quick_diff.py, in seconds per variant.

This is `try_styles.py` without the build: same variant layout, same table, but each candidate is
compiled with /FA and diffed against the original straight out of `_original/` instead of going
through a link and a reccmp run. A variant costs a few seconds rather than minutes, so trying a
dozen forms of a function becomes a triage loop instead of an afternoon.

Put each complete .cpp in
    build-RelWithDebInfo/batch/variants/<function>/<style>.cpp
then run this. The original file is saved as _original.cpp.bak in that directory before the first
run, so a bad set of variants cannot lose it, and it is scored as `_original` alongside the
variants. The winner is left in the source tree; on a tie with the original, the original stays.

usage:
  quick_styles.py FunctionName [-s] [--structural] [style ...]

`-s` scores with `[esp + N]` offsets kept (quick_diff -s), which is what makes declaration order
and slot assignment visible; use it once everything else matches.

`--structural` ranks by structure instead (quick_diff --structural): fewest mismatched mnemonics
(`delta`) first, then the mnemonic-sequence ratio (`kind`), and the plain ratio only to break what
is left. The ratio is mostly register naming, so it can prefer a variant with the wrong instruction
mix; on processPeasantSpawnAndDespawnCycle the structurally better form (delta 7 -> 2) scored lower.

The score is quick_diff's difflib ratio, which is NOT the reccmp percentage: it is stricter about
register names and looser about stack offsets and constants. Use it to rank the forms, then confirm
the winner with `reccmp_report.py --run`. Ties are printed rather than broken for you - prefer the
form that reads best, which the style notes in AGENTS.md ask for anyway.

Do not run this while a build is running: both write the same PDB.
"""

import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

import common

BATCH = Path(__file__).resolve().parent
VARIANTS = common.TMP / "variants"
RATIO = re.compile(r"ratio\s+([0-9.]+)")
STRUCTURE = re.compile(r"kind ([0-9.]+)  shape ([0-9.]+)  delta (\d+) *(.*)")


def measure(target, keep_slots, out_dir, structural=False):
    """(score, label, error output). Scores compare with `>`; a structural one is (-delta, kind, ratio)."""
    env = dict(os.environ)
    env["QD_OUT"] = out_dir
    argv = [sys.executable, str(BATCH / "quick_diff.py"), str(target), "-q"]
    if keep_slots:
        argv.append("-s")
    if structural:
        argv.append("--structural")
    proc = subprocess.run(argv, capture_output=True, text=True, env=env)
    out = proc.stdout + proc.stderr
    found = RATIO.search(out)
    if not found:
        return None, None, out
    ratio = float(found.group(1)) * 100
    if not structural:
        return ratio, "%.4f%%" % ratio, None
    st = STRUCTURE.search(out)
    if not st:
        return None, None, out
    kind, delta = float(st.group(1)), int(st.group(3))
    label = "delta %-3d kind %.4f  ratio %.4f%%  %s" % (delta, kind, ratio, st.group(4))
    return (-delta, kind, ratio), label, None


def main():
    argv = sys.argv[1:]
    if not argv:
        sys.exit(__doc__)
    func = argv.pop(0)
    keep_slots = "-s" in argv
    structural = "--structural" in argv
    styles = [a for a in argv if a not in ("-s", "--structural")]

    vdir = VARIANTS / func
    if not vdir.is_dir():
        sys.exit("no variants in %s" % vdir)
    styles = styles or sorted(p.stem for p in vdir.glob("*.cpp") if p.stem != "_original.cpp")

    matches = [p for p in Path("src/OpenSHC").rglob(func + ".cpp")]
    if len(matches) != 1:
        sys.exit("expected exactly one src/OpenSHC/**/%s.cpp, found %d" % (func, len(matches)))
    target = matches[0]

    backup = vdir / "_original.cpp.bak"
    if not backup.exists():
        shutil.copy(target, backup)

    # quick_diff writes <QD_OUT>/x.asm, so keep this run out of the way of a concurrent
    # quick_diff.py or quick_reorder.py
    out_dir = "styles_" + func

    results = []
    try:
        # the committed source is a candidate too: a variant that merely ties it must not
        # replace it (that happened: an identical-scoring variant was left in the tree)
        shutil.copy(backup, target)
        ratio, label, err = measure(target, keep_slots, out_dir, structural)
        results.append((ratio, '_original'))
        print("%-32s %s" % ('_original', "COMPILE FAIL" if ratio is None else label))
        for style in styles:
            shutil.copy(vdir / (style + ".cpp"), target)
            common.format_file(target)
            ratio, label, err = measure(target, keep_slots, out_dir, structural)
            results.append((ratio, style))
            # four decimals: a variant printing the same first decimal as the baseline has
            # repeatedly turned out to be slightly below it, which is one instruction
            print("%-32s %s" % (style, "COMPILE FAIL" if ratio is None else label))
            if err:
                for line in err.splitlines():
                    if "error" in line:
                        print("    " + line.strip()[:160])
    except KeyboardInterrupt:
        shutil.copy(backup, target)
        common.format_file(target)
        sys.exit("\ninterrupted; original restored")

    ranked = sorted((r for r in results if r[0] is not None), reverse=True)
    if not ranked:
        shutil.copy(backup, target)
        common.format_file(target)
        sys.exit("every variant failed to compile; original restored")

    best = ranked[0][0]
    tied = [s for r, s in ranked if r == best]
    if structural:
        print("\nbest delta %d, kind %.4f, ratio %.4f%% achieved by: %s"
              % (-best[0], best[1], best[2], ", ".join(tied)))
    else:
        print("\nbest %.4f%% achieved by: %s" % (best, ", ".join(tied)))
    keep = '_original' if '_original' in tied else tied[0]
    if len(tied) > 1:
        print("(tied -- keeping %s; pick whichever reads best)" % keep)
    print("quick_diff ratio, not the reccmp score: confirm with reccmp_report.py --run")

    shutil.copy(backup if keep == '_original' else vdir / (keep + ".cpp"), target)
    common.format_file(target)
    (vdir / "quick_results.json").write_text(
        json.dumps({s: r for r, s in results if r is not None}, indent=1), encoding="utf-8")


if __name__ == "__main__":
    main()
