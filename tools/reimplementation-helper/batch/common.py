"""Shared helpers for the batch reimplementation scripts.

All scripts operate on the files listed in cmake/openshc-sources.txt.local and
change the working directory to the repository root.
"""

import difflib
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
# directory the script was started from, to resolve relative command line paths
INVOCATION_DIR = Path.cwd()
os.chdir(ROOT)

# override with OPENSHC_SOURCES_LIST=<file> to work on a different selection
SOURCES_LIST = Path(os.environ.get("OPENSHC_SOURCES_LIST", "cmake/openshc-sources.txt.local"))
# override with OPENSHC_PRESET=<preset> (Debug, Release) to build another CMakePresets.json preset
PRESET = os.environ.get("OPENSHC_PRESET", "RelWithDebInfo")
BUILD_DIR = Path("build-" + PRESET)
# scratch directory inside the (git-ignored) build directory
TMP = BUILD_DIR / "batch"
TMP.mkdir(parents=True, exist_ok=True)
# override with OPENSHC_TARGET=<target> to build a different target; reccmp compares the executable
TARGET = os.environ.get("OPENSHC_TARGET", "OpenSHC.exe")
RECCMP_DIR = Path("reccmp/exe")
DIFF_JSON = RECCMP_DIR / "diff.json"

FUNCTION_RE = re.compile(r"//\s*FUNCTION:\s*STRONGHOLDCRUSADER\s+(0x[0-9A-Fa-f]+)")
ORIGINAL_EXE = Path("_original/Stronghold Crusader.exe")
# ---------------------------------------------------------------- original image


class OriginalImage(object):
    """The original executable's bytes, addressable by virtual address."""

    def __init__(self, path=ORIGINAL_EXE):
        import struct
        self.data = d = Path(path).read_bytes()
        pe = struct.unpack_from("<I", d, 0x3c)[0]
        nsec = struct.unpack_from("<H", d, pe + 6)[0]
        opt = struct.unpack_from("<H", d, pe + 20)[0]
        self.image_base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
        # (virtual size, rva, raw size, raw offset) per section
        self.sections = [struct.unpack_from("<IIII", d, pe + 24 + opt + 40 * i + 8) for i in range(nsec)]

    def off(self, va):
        """File offset of a virtual address, or None outside every section."""
        rva = va - self.image_base
        for vsize, vaddr, rsize, raw in self.sections:
            if vaddr <= rva < vaddr + max(vsize, rsize):
                return rva - vaddr + raw
        return None

    def read(self, va, size):
        o = self.off(va)
        if o is None:
            raise ValueError("address %#x is outside the image" % va)
        return self.data[o:o + size]


_original_image = None


def original_image():
    global _original_image
    if _original_image is None:
        _original_image = OriginalImage()
    return _original_image


def function_address(text):
    """The `// FUNCTION:` address of a source file's text."""
    m = FUNCTION_RE.search(text)
    return int(m.group(1), 16) if m else None
# ---------------------------------------------------------------- pdb server

# mspdbsrv.exe is a per-user singleton keyed on _MSPDBSRV_ENDPOINT_, and every worktree carries its
# own copy of the toolchain. Sharing one endpoint makes cl.exe talk to whichever copy started first
# and fail with "fatal error C1090: PDB API call failed, error code '23'" (or C1033). build.bat
# derives this same name, so setting it here keeps the two in step and also covers the scripts that
# drive cl.exe or cmake directly instead of going through build.bat.
PDB_ENDPOINT = "openshc_" + ROOT.name
PDB_ERROR_RE = re.compile(r"fatal error C10(90|33)")


def fresh_pdb_endpoint():
    """A previously unused endpoint name for this worktree.

    An endpoint can wedge in a way that outlives every mspdbsrv.exe using it: the name stays
    unusable, and `cl.exe` keeps failing with C1090 no matter how often the server is killed and
    restarted. Six consecutive builds failed that way once, across a fresh PCH and PDBs, while the
    same tree built first try under a different name. So when killing the server does not help,
    move to a new name rather than retrying into the same one.
    """
    return "%s_%d" % (PDB_ENDPOINT, os.getpid())


def build_env(endpoint=None):
    """Environment for anything that runs cl.exe, with this worktree's PDB endpoint.

    An endpoint already set in the environment wins, so a caller can pin one for a whole session.
    """
    env = dict(os.environ)
    if endpoint:
        env["_MSPDBSRV_ENDPOINT_"] = endpoint
    else:
        env.setdefault("_MSPDBSRV_ENDPOINT_", PDB_ENDPOINT)
    return env


def win_cmd(*args):
    """Argv for running a Windows command, through wine when we are not on Windows.

    The toolchain, build.bat and cmakew are Windows programs, so a Linux checkout drives them
    under wine; `cmd` does not exist there as a bare executable. Set WINEPREFIX, and see
    build_parallel.py for what else a wine run needs.
    """
    return (["cmd", "/c"] if os.name == "nt" else ["wine", "cmd", "/c"]) + list(args)


def kill_pdb_server():
    """Stop this worktree's mspdbsrv.exe only.

    Killing every instance by image name takes down the PDB server of any other worktree that is
    building at the same time and fails their build with the same C1090.
    """
    if os.name != "nt":
        # The equivalent under wine would be killing by image name, which is exactly what this
        # avoids: it would take down every prefix's server, not this worktree's.
        sys.stderr.write("note: not stopping mspdbsrv.exe; only implemented on Windows\n")
        return
    subprocess.run(["powershell", "-NoProfile", "-Command",
                    "Get-Process mspdbsrv -ErrorAction SilentlyContinue | "
                    "Where-Object { $_.Path -like '%s*' } | "
                    "Stop-Process -Force -ErrorAction SilentlyContinue"
                    % str(ROOT).replace("'", "''")],
                   capture_output=True)


def list_files(existing_only=True):
    if not SOURCES_LIST.exists():
        # without a list CMake builds every source, see CMakeLists.txt
        return sorted(p.as_posix() for p in Path("src/OpenSHC").rglob("*.cpp"))
    files = [line.strip() for line in SOURCES_LIST.read_text().splitlines() if line.strip()]
    if not existing_only:
        return files
    missing = [f for f in files if not Path(f).exists()]
    if missing:
        print("warning: %d listed file(s) do not exist, e.g. %s" % (len(missing), missing[0]), file=sys.stderr)
    return [f for f in files if Path(f).exists()]


def repo_relative(path):
    """Turn a command line path (relative to where the script was started) into a repo-relative posix path."""
    return (INVOCATION_DIR / path).resolve().relative_to(ROOT).as_posix()


def clang_format():
    """Locate a clang-format that understands the repo's .clang-format (needs a recent version)."""
    exe = os.environ.get("CLANG_FORMAT") or shutil.which("clang-format")
    if not exe:
        sys.exit("clang-format not found; pip install clang-format or set CLANG_FORMAT")
    return exe


def format_file(path):
    subprocess.run([clang_format(), "-i", "-style=file", str(path)], check=True)


def read_text(path):
    # some sources contain non-UTF-8 bytes; latin-1 round-trips them unchanged
    try:
        return Path(path).read_text(encoding="utf-8")
    except UnicodeDecodeError:
        return Path(path).read_text(encoding="latin-1")


def write_text(path, text):
    # always write UTF-8/LF (the Windows default encoding would corrupt non-ASCII comments)
    Path(path).write_text(text, encoding="utf-8", newline="\n")


def function_body_span(text, start=0):
    """Return (begin, end) of the function whose '// FUNCTION:' marker is at/after start.

    begin is the start of the marker line, end is one past the closing brace.
    """
    i = text.index("// FUNCTION:", start)
    i = text.rindex("\n", 0, i) + 1
    k = text.index("{", text.index("\n", i))
    depth = 0
    while True:
        if text[k] == "{":
            depth += 1
        elif text[k] == "}":
            depth -= 1
            if depth == 0:
                return i, k + 1
        k += 1


# ---------------------------------------------------------------- reccmp


def run_reccmp():
    # --ignore-security-cookie is not cosmetic: src/OpenSHC/Globals/MSVC_SecurityCookie.hpp declares a
    # resolver on 0x00B94220, which is the game's own __security_cookie. With the data resolvers enabled
    # reccmp therefore names the original's prologue read through that resolver and ours as
    # __security_cookie, and reports the pair as a mismatch although it is the same address. Every /GS
    # function then reads 1-3 points low - six functions looked like regressions this way.
    result = subprocess.run(
        ["cmd", "/c", str(RECCMP_DIR / "run.bat"), "reccmp-reccmp", "--target", "STRONGHOLDCRUSADER", "--resolve-wrapped-calls", "--ignore-security-cookie", "--quiet", "--cache", "--json", "diff.json"],
        capture_output=True, text=True, stdin=subprocess.DEVNULL)
    if result.returncode:
        sys.exit("reccmp failed:\n" + result.stdout[-800:] + result.stderr[-800:])


def warn_if_stale():
    """Warn when diff.json predates a source file it is supposed to describe.

    build.bat exits 0 even when compilation failed, so a failed build leaves the previous
    DLL and the previous diff.json in place and every reccmp number silently describes the
    code as it was before the edit. That has been mistaken for "the change was neutral"
    more than once, so say it out loud.
    """
    try:
        built = DIFF_JSON.stat().st_mtime
    except OSError:
        return
    newer = [f for f in list_files() if Path(f).exists() and Path(f).stat().st_mtime > built]
    if newer:
        sys.stderr.write(
            "warning: %d source file(s) are newer than the last reccmp run, e.g. %s.\n"
            "         Re-build (and check for BUILD_FAIL) before trusting these numbers.\n"
            % (len(newer), newer[0]))


def load_diff():
    warn_if_stale()
    return {int(e["address"], 16): e for e in json.loads(DIFF_JSON.read_text())["data"]}


def entries(byaddr, files=None):
    """Yield (file, reccmp entry or None, address string) for every FUNCTION marker in the list files."""
    for f in files if files is not None else list_files(existing_only=False):
        try:
            text = read_text(f)
        except OSError:
            yield f, None, "MISSING"
            continue
        for address in FUNCTION_RE.findall(text):
            yield f, byaddr.get(int(address, 16)), address


SOURCE_LINE_RE = re.compile(r"\.cpp:(\d+)\)")
REGISTERS = r"(?:e?(?:ax|bx|cx|dx|si|di|bp|sp)|[abcd][lh])"


def diff_rows(entry):
    """Yield (kind, text, source line) for every row of a reccmp diff, in order.

    kind is "both", "orig" or "recomp"; text is the row as reccmp prints it, instruction
    first. Only our side carries a source annotation, so the line is carried forward until
    the next one appears. Every script that reads a diff goes through here.
    """
    line = None
    for hunk in entry.get("diff") or []:
        for block in hunk[1]:
            for kind, rows in block.items():
                for row in rows:
                    if kind != "orig":
                        m = SOURCE_LINE_RE.search(row[1])
                        if m:
                            line = int(m.group(1))
                    yield kind, row[1], line


def instruction(text):
    """A diff row without its source annotation."""
    return text.split("\t")[0].strip()


def canonical(text, registers=True):
    """An instruction with call targets, template arguments and absolute addresses folded away.

    With registers=False the register names go too, so that a difference which is only the
    allocator's choice of register compares equal. This is for spotting *structural*
    differences; _normalize below answers a different question (see normalized_ratio) and
    deliberately folds more, so the two are not interchangeable.
    """
    s = instruction(text)
    s = re.sub(r"<OFFSET\d+>|trampoline<[^>]*>|FunctionResolver::\S+", "T", s)
    s = re.sub(r"<[^>]*>", "<T>", s)
    s = re.sub(r"0x[0-9a-f]{5,}", "A", s)
    if not registers:
        s = re.sub(r"\b%s\b" % REGISTERS, "r", s)
    return s


def _normalize(line):
    """Reduce an asm line so call targets, resolver names and absolute addresses compare equal."""
    s = line.split("\t")[0].strip()
    if s.startswith("call"):
        return "call"
    if (s.startswith("jmp <") or s.startswith("jmp trampoline") or s.startswith("jmp FunctionResolver")
            or s.startswith("jmp OpenSHC") or re.match(r"jmp -?0x[0-9a-f]{3,}$", s)):
        return "tailjmp"
    s = re.sub(r"StructResolver::Instance<[^>]*>::(instance|ptr)( \(DATA\))?", "G", s)
    s = re.sub(r"0x1[0-9a-f]{7}|0x[0-9a-f]{6,}", "G", s)
    s = re.sub(r"<OFFSET\d+>", "G", s)
    return s


def _asm_lines(entry):
    orig, recomp = [], []
    for kind, row, _ in diff_rows(entry):
        if kind != "recomp":
            orig.append(row)
        if kind != "orig":
            recomp.append(row)
    return orig, recomp


def normalized_ratio(entry):
    """Match ratio ignoring call/tail-jump targets and resolver addresses.

    100% here means only call-target differences remain ("Reimplemented").
    """
    if float(entry["matching"]) >= 1:
        return 1.0
    orig, recomp = _asm_lines(entry)
    if not orig:
        return float(entry["matching"])
    return difflib.SequenceMatcher(
        None, [_normalize(x) for x in orig], [_normalize(x) for x in recomp], autojunk=False).ratio()


def print_diff(entry):
    print("### %s %.1f%% norm %.1f%%" % (entry["name"], float(entry["matching"]) * 100, normalized_ratio(entry) * 100))
    for kind, row, _ in diff_rows(entry):
        s = re.sub(r"FunctionResolver::Resolver<.*?,&([\w:]+),\d>::GameFunction.*", r"<\1>", row)
        s = re.sub(r"StructResolver::Instance<([\w:]+),\d+>::", r"I<\1>::", s)
        print({"both": " ", "orig": "-", "recomp": "+"}[kind] + s)


# ---------------------------------------------------------------- resolver index


RESOLVER_RE = re.compile(
    r"MACRO_FUNCTION_RESOLVER\((.*?),\s*(?:true|false),\s*Address::SHC_3BB0A8C1_(0x[0-9A-Fa-f]+),"
    r"\s*&([\w:\s]+?)\)\s*(\w+);", re.S)
NAMESPACE_TOKEN_RE = re.compile(r"namespace (\w+) \{|\} // namespace (\w+)")


def resolver_index():
    """Index every MACRO_FUNCTION_RESOLVER in src/OpenSHC/**/*.func.hpp.

    Each entry: addr, target (fully qualified function), name (resolver name),
    funcns (fully qualified *_Func namespace), inc (header to include), sig.
    """
    index = []
    for f in Path("src/OpenSHC").rglob("*.func.hpp"):
        text = f.read_text(encoding="utf-8", errors="replace")
        for m in RESOLVER_RE.finditer(text):
            sig, addr, target, name = m.groups()
            target = re.sub(r"\s+", "", target)
            stack = []
            for t in NAMESPACE_TOKEN_RE.finditer(text, 0, m.start()):
                if t.group(1):
                    stack.append(t.group(1))
                elif stack:
                    stack.pop()
            if not target.startswith("OpenSHC::"):
                target = "::".join(stack[:-1] + [target])
            index.append(dict(addr=int(addr, 16), target=target, name=name, funcns="::".join(stack),
                              inc=f.as_posix()[4:], sig=" ".join(sig.split())))
    return index
