"""Score source variants of one function the way the full build compiles it: inside its visibility unit.

usage:
  unit_variants.py FunctionName SPEC.py [-s] [-j N]

quick_styles.py compiles a variant on its own, which is fast and right for most functions. It is wrong for
a function in a group of cmake/function-visibility.txt: the build compiles the whole group as one
translation unit (build-RelWithDebInfo/function-visibility-units/unit_NNN.cpp), the compiler then knows
which registers and globals each callee in the group touches, and keeps values across those calls that a
lone compile has to reload. UpdateGranary keeps a startResources value in ebx across
computeResourceSumForBuilding only in its unit, so a lone compile cannot show whether a variant fixes or
breaks that.

This writes the variants with make_variants.py (same SPEC.py format), then compiles each one - and the
current source - inside a copy of its unit, diffs the function against the original with quick_diff.py,
and prints the scores. Variants run in parallel, -j at a time (default 4); each gets its own QD_OUT folder.
A unit of a few hundred functions takes about a minute per compile, so measure a handful of variants per
run, and confirm the winner with a build and reccmp_report.py: these are quick_diff ratios, not reccmp
percentages. A function that is in no unit is compiled on its own, exactly like quick_styles.py.

The units come from the last configure, so the function's unit has to be in the current build list
(unit_build_list.py). Nothing is written to the source tree.
"""

import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import common

if os.name != "nt":
    import build_parallel

UNITS = common.BUILD_DIR / "function-visibility-units"
# the marker of the build's target and the definition after it; the other target's marker can stand between them
MARKER_RE = re.compile(
    r"//\s*FUNCTION:\s*%s\s+0x[0-9A-Fa-f]+[^\n]*\n(?:\s*// FUNCTION:[^\n]*\n)*[^\n(]*\(" % common.TARGET_NAME)
RATIO_RE = re.compile(r"ratio ([0-9.]+)\s+orig (\d+) ours (\d+)")


def compiler_path(path):
    """A repository path spelled as the compiler sees it (a drive-letter path under wine)."""
    path = Path(path).resolve()
    if os.name == "nt":
        return path.as_posix()
    return build_parallel.native_to_win(path).replace("\\", "/")


def find_unit(source):
    """(unit text, include line) of the visibility unit that compiles `source`, or (None, None)."""
    suffix = "/" + source + '"'
    for unit in sorted(UNITS.glob("unit_*.cpp")):
        text = common.read_text(unit)
        for line in text.splitlines():
            if line.startswith("#include") and line.endswith(suffix):
                return text, line
    return None, None


def wrapper(name, variant, source, unit_text, include_line, marker, outdir):
    """Write the file quick_diff.py compiles for one variant; return its path."""
    text = common.read_text(variant)
    # the variant lives in the build tree, so its own `../` includes must point back at the source folder
    src_dir = compiler_path(Path(source).parent)
    text = re.sub(r'^#include "\.\./', '#include "%s/../' % src_dir, text, flags=re.M)
    fixed = outdir / ("v_" + name + ".cpp")
    common.write_text(fixed, text)
    if unit_text is None:
        return fixed
    unit = unit_text.replace(include_line, '#include "%s"' % compiler_path(fixed))
    # quick_diff takes the function to diff from the first FUNCTION marker of the file it is given
    unit += "\n#if 0\n%s)\n#endif\n" % marker
    wrapped = outdir / ("u_" + name + ".cpp")
    common.write_text(wrapped, unit)
    return wrapped


def score(name, path, slots):
    env = dict(os.environ, QD_OUT="unit_" + name)
    cmd = [sys.executable, str(Path(__file__).resolve().parent / "quick_diff.py"), str(path.resolve()), "-q"]
    if slots:
        cmd.append("-s")
    r = subprocess.run(cmd, env=env, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    m = RATIO_RE.search(r.stdout)
    if not m:
        lines = (r.stdout + r.stderr).strip().splitlines()
        return name, None, lines[-1] if lines else "no output"
    return name, float(m.group(1)), "orig %s ours %s" % (m.group(2), m.group(3))


def main():
    argv = sys.argv[1:]
    args = [a for a in argv if not a.startswith("-")]
    if "-j" in argv:
        jobs = int(argv[argv.index("-j") + 1])
        args.remove(argv[argv.index("-j") + 1])
    else:
        jobs = 4
    if len(args) != 2:
        sys.exit(__doc__)
    func, spec = args
    here = Path(__file__).resolve().parent
    r = subprocess.run([sys.executable, str(here / "make_variants.py"), func, str(common.INVOCATION_DIR / spec)])
    if r.returncode:
        sys.exit(r.returncode)
    matches = list(Path("src/OpenSHC").rglob(func + ".cpp"))
    source = matches[0].as_posix()
    marker = MARKER_RE.search(common.read_text(source)).group(0)
    unit_text, include_line = find_unit(source)
    if unit_text is None:
        print("%s is in no visibility unit of the current configure; compiling it on its own" % source)
    vdir = common.TMP / "variants" / func
    work = common.TMP / "unit_variants" / func
    work.mkdir(parents=True, exist_ok=True)
    for old in work.glob("*.cpp"):
        old.unlink()
    variants = [("(current)", Path(source))] + [(p.stem, p) for p in sorted(vdir.glob("*.cpp"))]
    jobs_list = [(n, wrapper(re.sub(r"\W", "_", n), p, source, unit_text, include_line, marker, work))
                 for n, p in variants]
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        results = list(pool.map(lambda j: score(re.sub(r"\W", "_", j[0]), j[1], "-s" in argv), jobs_list))
    width = max(len(n) for n, _ in jobs_list)
    for (n, _), (_, ratio, info) in zip(jobs_list, results):
        print("%-*s  %s  %s" % (width, n, "%.4f" % ratio if ratio is not None else "  FAIL", info))
    print("quick_diff ratios inside the unit, not reccmp percentages: confirm the winner with a build")


if __name__ == "__main__":
    main()
