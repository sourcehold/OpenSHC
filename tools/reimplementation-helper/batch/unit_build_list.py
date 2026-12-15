"""Write a build list that measures functions the way the full build does: with their whole visibility unit.

usage:
  unit_build_list.py FILE.cpp... [--append] [--dry-run]

With OPENSHC_FUNCTION_VISIBILITY_UNITS on (the default), every function listed in
cmake/function-visibility.txt is compiled together with the rest of its group - a proven span of the
original's translation unit, or a caller with the callees it must see. The compiler then knows which
registers and globals those callees touch, and the codegen of the whole group changes with it. A narrow
build list that holds only the target leaves the group incomplete, so the target is measured against a
different unit and its score does not match the status file: in one session UpdateGranary read 28.4% and
UpdateArmory 37.6% in a narrow build, against 60.9% and 69.4% with their 255-file span.

This writes cmake/openshc-sources.txt.local with every .cpp of each target's group, in manifest order,
followed by any target that is in no group. --append adds to the existing list instead of replacing it.

The data resolvers (enable_reimplemented_data.py) pull in the constructors of every global the group
touches, so the first link of such a list usually fails with unresolved constructors; link_fix.py adds
the missing files and rebuilds until it links. Then run enable_local_functions.py if link_fix.py did not.
"""

import os
import re
import sys
from pathlib import Path

import common

MANIFEST = Path("cmake/function-visibility.txt")
DEFINITION_RE = re.compile(r"//\s*FUNCTION:\s*STRONGHOLDCRUSADER\s+0x[0-9A-Fa-f]+[^\n]*\n[^\n(]*?([\w:~]+)\s*\(")


def manifest_groups():
    """The manifest's groups as lists of qualified names: one per proven span and one per caller entry."""
    groups, current = [], None
    for line in common.read_text(MANIFEST).splitlines():
        stripped = line.strip()
        if line.startswith("# span"):
            current = []
            groups.append(current)
        elif not stripped or stripped.startswith("#"):
            continue
        elif not line[0].isspace():
            if stripped.startswith("inline "):
                continue  # declares a header function; it joins no group
            current = [stripped.split()[0]]
            groups.append(current)
        elif current is not None:
            current.append(stripped.split()[-1])  # `inline NAME` sees NAME; listing its file is harmless
    return groups


def qualified_name(path):
    """OpenSHC::Ns::Class::name for a source file: the folders give the scope, the definition the name."""
    m = DEFINITION_RE.search(common.read_text(path))
    if not m:
        return None
    scope = Path(path).parent.as_posix().split("/")[1:]  # drop "src"
    return "::".join(scope + [m.group(1).split("::")[-1]])


def file_of(name, cache={}):
    """The .cpp that defines a qualified name, or None."""
    if name in cache:
        return cache[name]
    parts = name.split("::")
    folder = Path("src", *parts[:-1])
    found = None
    candidate = folder / (parts[-1] + ".cpp")
    if candidate.exists():
        found = candidate.as_posix()
    elif folder.is_dir():
        # a file named after something else (Constructor_X.cpp, a file holding several functions)
        for cpp in sorted(folder.glob("*.cpp")):
            text = common.read_text(cpp)
            if any(m.group(1).split("::")[-1] == parts[-1] for m in DEFINITION_RE.finditer(text)):
                found = cpp.as_posix()
                break
    cache[name] = found
    return found


def main():
    argv = sys.argv[1:]
    targets = [common.repo_relative(a) for a in argv if not a.startswith("-")]
    if not targets:
        sys.exit(__doc__)
    groups = manifest_groups()
    out = []
    if "--append" in argv:
        out = common.list_files(existing_only=False)
    missing = []
    for target in targets:
        name = qualified_name(target)
        group = next((g for g in groups if name in g), None) if name else None
        names = group or []
        for member in names:
            path = file_of(member)
            if path is None:
                missing.append(member)
            elif path not in out:
                out.append(path)
        if target not in out:
            out.append(target)
        print("%s: %s" % (target, "%d-function group" % len(names) if group else "in no group"), file=sys.stderr)
    for member in missing:
        print("note: no .cpp found for %s" % member, file=sys.stderr)
    if "--dry-run" in argv:
        print("\n".join(out))
        return
    common.write_text(common.SOURCES_LIST, "".join(f + "\n" for f in out))
    print("%d file(s) written to %s" % (len(out), common.SOURCES_LIST), file=sys.stderr)


if __name__ == "__main__":
    main()
