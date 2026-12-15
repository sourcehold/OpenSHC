"""Add the sources a narrowed build list is missing at link time, and rebuild until it links.

usage:
  link_fix.py [-j N] [--rounds N]      build, add what the link misses, repeat
  link_fix.py LOG...                   only read link errors from saved build output and extend the list

With the data resolvers enabled (enable_reimplemented_data.py) every global a compiled function touches
is our own object, so its constructor and destructor have to be linked, and so do the
`StructResolver::ConstructedInstance<...>` initialisers in src/OpenSHC/Global/Init. A build list made
for one function or one visibility unit (unit_build_list.py) leaves most of those out, and the link then
fails with a dozen `unresolved external symbol` lines. Each one names a function; this finds the .cpp
that defines it, appends it to cmake/openshc-sources.txt.local and, in the default mode, re-runs
enable_local_functions.py and build_parallel.py until the build links or a round adds nothing. Adding a
constructor can pull in further globals, so it usually takes two or three rounds.

It only adds files. Each one also gets its resolver enabled, so check that the added functions are
finished (normally they are: constructors and destructors) before trusting measurements of their callers.
"""

import re
import subprocess
import sys
from pathlib import Path

import common

UNRESOLVED_RE = re.compile(r'unresolved external symbol "([^"]*)"')
# `public: __thiscall OpenSHC::Map::TileMapState::~TileMapState(void)`, `void __cdecl OpenSHC::Global::DoNothing(void)`
FUNCTION_RE = re.compile(r"__(?:thiscall|cdecl|stdcall|fastcall) ([\w:~]+)\(")
INSTANCE_RE = re.compile(r"ConstructedInstance<class ([\w:]+),\d+>::instance")
DEFINITION_RE = re.compile(r"//\s*FUNCTION:[^\n]*\n[^\n(]*?([\w:~]+)\s*\(")


def sources():
    return sorted(Path("src/OpenSHC").rglob("*.cpp"))


def defining_files(symbol):
    """The .cpp files that define what one unresolved symbol names."""
    m = INSTANCE_RE.search(symbol)
    if m:
        # the dynamic initialiser of a constructed global lives beside other Global/Init files
        cls = m.group(1)
        pattern = re.compile(r"ConstructedInstance<\s*%s\s*," % re.escape(cls))
        return [p.as_posix() for p in sources() if pattern.search(common.read_text(p))]
    m = FUNCTION_RE.search(symbol)
    if not m:
        return []
    parts = m.group(1).split("::")
    name = parts[-1]
    if len(parts) >= 2 and name.lstrip("~") == parts[-2]:
        # constructor or destructor: often a file of its own, sometimes named after the class
        pattern = re.compile(r"\b%s::%s\s*\(" % (re.escape(parts[-2]), re.escape(name)))
        return [p.as_posix() for p in sources() if pattern.search(common.read_text(p))]
    folder = Path("src", *parts[:-1])
    candidate = folder / (name + ".cpp")
    if candidate.exists():
        return [candidate.as_posix()]
    hits = []
    for p in sorted(folder.glob("*.cpp")) if folder.is_dir() else []:
        if any(d.group(1).split("::")[-1] == name for d in DEFINITION_RE.finditer(common.read_text(p))):
            hits.append(p.as_posix())
    return hits


def extend(log_text):
    """Append the files the log's unresolved symbols need; return what was added."""
    listed = common.list_files(existing_only=False)
    added = []
    for symbol in sorted(set(UNRESOLVED_RE.findall(log_text))):
        files = defining_files(symbol)
        if not files:
            print("no source found for: %s" % symbol, file=sys.stderr)
        for f in files:
            if f not in listed and f not in added:
                added.append(f)
    if added:
        with open(common.SOURCES_LIST, "a", encoding="utf-8", newline="\n") as out:
            out.write("".join(f + "\n" for f in added))
    return added


def main():
    argv = sys.argv[1:]
    logs = [a for a in argv if not a.startswith("-") and Path(common.INVOCATION_DIR / a).is_file()]
    if logs:
        for f in extend("".join(common.read_text(common.INVOCATION_DIR / l) for l in logs)):
            print(f)
        return
    jobs = argv[argv.index("-j") + 1] if "-j" in argv else None
    rounds = int(argv[argv.index("--rounds") + 1]) if "--rounds" in argv else 6
    here = Path(__file__).resolve().parent
    log = common.TMP / "link_fix.log"
    for n in range(1, rounds + 1):
        subprocess.run([sys.executable, str(here / "enable_local_functions.py")], check=True,
                       stdout=subprocess.DEVNULL)
        cmd = [sys.executable, str(here / "build_parallel.py")] + (["-j", jobs] if jobs else [])
        # to a file, not a pipe: under wine mspdbsrv.exe can inherit the pipe and keep it open
        with open(log, "w", encoding="utf-8") as out:
            code = subprocess.run(cmd, stdout=out, stderr=subprocess.STDOUT).returncode
        text = common.read_text(log)
        if code == 0 and "BUILD_OK" in text:
            print("round %d: BUILD_OK" % n)
            return
        added = extend(text)
        if not added:
            sys.stdout.write("\n".join(l for l in text.splitlines() if "error" in l.lower())[-3000:] + "\n")
            sys.exit("round %d: BUILD_FAIL and nothing left to add (full output: %s)" % (n, log))
        print("round %d: added %d file(s)" % (n, len(added)))
        for f in added:
            print("  " + f)
    sys.exit("still failing after %d rounds (full output: %s)" % (rounds, log))


if __name__ == "__main__":
    main()
