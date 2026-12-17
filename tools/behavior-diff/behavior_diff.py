"""Run each reimplemented function and its original side by side in an emulator and compare what they do.

usage:
    python behavior_diff.py matches.json [--status FILE] [--below 100] [--pilot N] [--functions ADDR,...]
                            [--inputs N] [--budget N] [-j JOBS] [--out results.jsonl]

For every selected function the original machine code (from `_original/`) and our compiled code (from
`build-RelWithDebInfo/DLL/OpenSHC.dll`) are executed with unicorn on the same generated inputs, and the
run is accepted only if both leave the same observable result:

* the same calls - into other game functions and into Windows - in the same order and with the
  same `this` and arguments (as many as the callee's declaration or import says it takes);
* the same return value (eax, edx:eax or st0, read off the decorated name), the same esp, and the
  callee-saved registers restored;
* the same contents of every byte of memory outside the function's own stack frame and parameter
  slots - globals, objects reached through pointers, the caller's frame;
* or, where a run cannot go on, the same reason for stopping: a call through a pointer that does not
  lead to code (a COM or virtual call on generated data), a write to read-only memory, a CPU exception.

What one run means. Both sides start from the same address space: the original executable and the
DLL mapped at their own bases, as in the game process. The DLL is built with every resolver off, as
committed, so our code reads and writes the original's globals at their original addresses and calls
the other game functions through their thunks into the original binary. Where our code calls one of
our functions directly, that function's first bytes are patched into a jump to its original, so every
callee runs the original's code on both sides and a difference can only come from the function under
test. A pointer to one of our copies (a vtable, a string, a function) counts as the original it stands
for.

Windows is not emulated. A call into it is recorded and answered with a generated value, and the run
goes on. The two sides link different C runtimes, which make their own bookkeeping calls inside a
function such as atol; those are answered but not compared.

Inputs. Memory nobody wrote is generated on first touch, page by page, as a function of the input
number and the address, so both sides read the same value from the same address whatever order they
read in. The original's initialised data is used as it is in the file; the game's zero-filled data is
generated, and the C runtime's is left zero as Windows would. Four profiles cycle with the input
number: all zero, mostly small integers, a mix with edge values and pointers into a heap arena, and a
wilder mix with random words; every profile but the first also draws the constants the original
compares against, so both arms of its tests are reached more often. `this` is the global instance of
the class when the game has one at a fixed address (half the inputs), otherwise an arena pointer;
registers and 16 stack argument words come from the same distribution.

What it does not show. Agreement on N inputs is evidence, not a proof: a path no input reaches is not
compared, and the report prints how much of the original's code the inputs reached. A path cut short
by an indirect call is compared up to that point only.
"""

import argparse
import json
import re
import struct
import sys
import time
import zlib
from concurrent.futures import ProcessPoolExecutor, as_completed
from dataclasses import dataclass
from pathlib import Path

import numpy as np
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86_const import X86_OP_IMM, X86_OP_REG
from unicorn import (UC_ARCH_X86, UC_HOOK_BLOCK, UC_HOOK_CODE, UC_HOOK_INTR, UC_HOOK_MEM_FETCH_PROT,
                     UC_HOOK_MEM_FETCH_UNMAPPED, UC_HOOK_MEM_READ_PROT, UC_HOOK_MEM_READ_UNMAPPED,
                     UC_HOOK_MEM_WRITE_PROT, UC_HOOK_MEM_WRITE_UNMAPPED, UC_MEM_WRITE_PROT,
                     UC_MODE_32, UC_PROT_EXEC, UC_PROT_READ, UC_PROT_WRITE, Uc,
                     UcError)
from unicorn.x86_const import (UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX, UC_X86_REG_ECX, UC_X86_REG_EDI,
                               UC_X86_REG_EDX, UC_X86_REG_EIP, UC_X86_REG_ESI, UC_X86_REG_ESP, UC_X86_REG_FP0,
                               UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_FPCW, UC_X86_REG_FPSW, UC_X86_REG_FPTAG,
                               UC_X86_REG_FS, UC_X86_REG_GDTR, UC_X86_REG_SS)

import unicorn.x86_const

import pe

ROOT = Path(__file__).resolve().parents[2]
ORIGINAL = ROOT / "_original" / "Stronghold Crusader.exe"
DLL = ROOT / "build-RelWithDebInfo" / "DLL" / "OpenSHC.dll"
STATUS = ROOT / "status" / "addresses-SHC-3BB0A8C1.txt"
GLOBALS = ROOT / "src" / "OpenSHC" / "Globals"
OS_FUNCTIONS = ROOT / "src" / "OpenSHC" / "OS.func.hpp"
SDK_LIBS = ROOT / "MSVC1400-SP1" / "VC" / "PlatformSDK" / "Lib"

PAGE = 0x1000
GRANULE = 0x10000  # generated memory is mapped this much at a time
MAX_GENERATED = 0x8000000  # a run that generates more than this has run out of budget, like a timeout
MASK = 0xFFFFFFFF

# Address space layout. Nothing here overlaps the executable (0x00400000-0x02491000) or the DLL.
STACK_BASE = 0x08000000
STACK_TOP = 0x08200000
ENTRY_ESP = STACK_TOP - 0x10000  # esp at the function's first instruction; the caller's frame is above
ARENA_BASE = 0x30000000  # generated pointers point in here
ARENA_SIZE = 0x01000000
GDT = 0x7FFC0000
TEB = 0x7FFD0000
IMPORT_STUBS = 0x7F000000  # one int3 per import: calling one stops the run, which answers it by name
RETURN_SENTINEL = 0x7F7F0000  # int3 too: the function's return address
INT3 = bytes([0xCC])

STACK_ARGS = 16
CALLEE_SAVED = (("ebx", UC_X86_REG_EBX), ("esi", UC_X86_REG_ESI), ("edi", UC_X86_REG_EDI), ("ebp", UC_X86_REG_EBP))
INPUT_REGS = (("eax", UC_X86_REG_EAX), ("ecx", UC_X86_REG_ECX), ("edx", UC_X86_REG_EDX)) + CALLEE_SAVED

# Words a generated value is drawn from. The edge values include the float bit patterns of
# 1.0, 0.5, 100.0 and -3.25 so that float fields see ordinary numbers too.
EDGE_VALUES = np.array(
    [0xFFFFFFFF, 1, 2, 0x7FFFFFFF, 0x80000000, 0xFFFF, 0x8000, 0x7FFF, 0xFF, 0x80, 100, 1000,
     0x3F800000, 0x3F000000, 0x42C80000, 0xC0500000],
    dtype=np.uint32,
)
# weights of zero, small integer, edge value, arena pointer, random word, and a constant the
# function under test compares against (or one either side of it)
PROFILES = (
    ("zero", (1, 0, 0, 0, 0, 0)),
    ("small", (45, 30, 5, 5, 0, 15)),
    ("mixed", (25, 20, 10, 20, 10, 15)),
    ("wild", (15, 10, 15, 25, 25, 10)),
)
MAX_IMPORT_CALLS = 1000


class Generator:
    """The contents of memory nobody wrote, as a pure function of (input number, address)."""

    def __init__(self, seed: int, dictionary: np.ndarray | None = None):
        self.seed = seed
        name, weights = PROFILES[seed % len(PROFILES)]
        self.profile = name
        if dictionary is None or not len(dictionary):
            weights = weights[:5] + (0,)
            dictionary = np.zeros(1, dtype=np.uint32)
        self.dictionary = dictionary
        self.p = np.array(weights, dtype=float) / sum(weights)
        self.cache: dict[int, bytes] = {}
        self._stack: bytes | None = None

    def words(self, key: int, count: int) -> np.ndarray:
        if self.p[0] == 1.0:
            return np.zeros(count, dtype=np.uint32)
        rng = np.random.default_rng([self.seed, key & MASK, key >> 32])
        kind = rng.choice(6, size=count, p=self.p)
        small = rng.integers(1, 33, count, dtype=np.uint32)
        edge = EDGE_VALUES[rng.integers(0, len(EDGE_VALUES), count)]
        pointer = (ARENA_BASE + rng.integers(0, ARENA_SIZE // 4, count, dtype=np.uint32) * 4).astype(np.uint32)
        random = rng.integers(0, 1 << 32, count, dtype=np.uint64).astype(np.uint32)
        constant = self.dictionary[rng.integers(0, len(self.dictionary), count)]
        return np.choose(kind, [np.zeros(count, dtype=np.uint32), small, edge, pointer, random, constant])

    def page(self, addr: int) -> bytes:
        if addr not in self.cache:
            self.cache[addr] = self.words(addr, PAGE // 4).astype("<u4").tobytes()
        return self.cache[addr]

    def stack(self) -> bytes:
        if self._stack is None:
            self._stack = self.words(STACK_BASE, (STACK_TOP - STACK_BASE) // 4).astype("<u4").tobytes()
        return self._stack

    def pointer(self, key: int) -> int:
        rng = np.random.default_rng([self.seed, key, 7])
        return ARENA_BASE + int(rng.integers(0, ARENA_SIZE // 4)) * 4


@dataclass
class Function:
    orig: int
    recomp: int
    name: str
    orig_size: int
    recomp_size: int
    returns: dict
    member: bool
    score: float | None = None


@dataclass
class Inputs:
    seed: int
    regs: dict[str, int]
    args: list[int]


@dataclass
class Outcome:
    stop: tuple  # ("ret",) / ("import", name) / ("jump", target, this, args) / ("fault", kind, addr) / ...
    regs: dict[str, int]
    st0: tuple | None
    fpu_top: int
    pages: dict[int, bytes]  # every page this side mapped, with its final contents
    blocks: set[tuple[int, int]]  # (start, size) of the translation blocks run inside the function
    calls: list[tuple]  # (callee, arguments) of every call into Windows or a game function, in order


class World:
    """The two images, loaded once and copied into every emulator instance."""

    def __init__(self, matches: list[dict], original: Path = ORIGINAL, dll: Path = DLL):
        self.exe = pe.load(str(original))
        self.dll = pe.load(str(dll))
        self.images = (self.exe, self.dll)
        self.stub_names: list[str] = []
        stub_of_name: dict[str, int] = {}
        self.iat_patches: list[tuple[int, int]] = []
        for image in self.images:
            for slot, name in image.imports.items():
                if name not in stub_of_name:
                    stub_of_name[name] = IMPORT_STUBS + 16 * len(self.stub_names)
                    self.stub_names.append(name)
                self.iat_patches.append((slot, stub_of_name[name]))

        # (page, prot, contents) of every image page mapped up front. A page of writable data
        # that is zero in the file is left out, so that it is generated like the rest of the
        # game state instead of always reading zero.
        self.image_pages: dict[int, tuple[int, bytes]] = {}
        for image in self.images:
            self.image_pages[image.base] = (UC_PROT_READ, image.headers[:PAGE].ljust(PAGE, b"\0"))
            for s in image.sections:
                prot = UC_PROT_READ | (UC_PROT_EXEC if s.executable else 0) | (UC_PROT_WRITE if s.writable else 0)
                end = s.va + ((max(s.virtual_size, len(s.data)) + PAGE - 1) & ~(PAGE - 1))
                for page in range(s.va, end, PAGE):
                    raw = s.data[page - s.va : page - s.va + PAGE].ljust(PAGE, b"\0")
                    if s.writable and image is self.exe and not raw.strip(b"\0"):
                        continue
                    self.image_pages[page] = (prot, raw)
        for slot, stub in self.iat_patches:
            self._patch(slot, struct.pack("<I", stub))

        # Every function of ours that stands for an original one starts with a jump to the
        # original, so that whatever the function under test calls - through a resolver thunk
        # or directly - runs the original's code on both sides. Run puts the function under
        # test back. A function shorter than the jump is left alone.
        self.redirects: dict[int, bytes] = {}
        for m in matches:
            recomp, orig, size = m.get("recomp"), m.get("orig"), m.get("recomp_size") or 0
            if m["kind"] != "function" or recomp is None or orig is None or size < 5:
                continue
            if not self.dll.is_code(recomp) or not self.exe.is_code(orig):
                continue
            self.redirects[recomp] = self.dll.read(recomp, 5)
            self._patch(recomp, b"\xe9" + struct.pack("<i", orig - (recomp + 5)))

        # unicorn slows down with every separate region, so consecutive pages of the same
        # protection go in as one
        self.image_regions: list[tuple[int, int, bytes]] = []
        start, prot, chunks = None, None, []
        for page in sorted(self.image_pages) + [None]:
            if page is not None and start is not None and page == start + PAGE * len(chunks):
                if self.image_pages[page][0] == prot:
                    chunks.append(self.image_pages[page][1])
                    continue
            if start is not None:
                self.image_regions.append((start, prot, b"".join(chunks)))
            if page is not None:
                start, (prot, raw) = page, self.image_pages[page]
                chunks = [raw]

        # A recompiled address that stands for an original one: our copy of a function, vtable,
        # global or string. Used to accept a stored pointer that differs only that way.
        self.recomp_to_orig: dict[int, int] = {}
        for m in matches:
            if m["recomp"] is not None and m["orig"] is not None:
                self.recomp_to_orig[m["recomp"]] = m["orig"]

        self.import_arg_bytes = import_argument_sizes(self.stub_names)
        self.runtime_range = runtime_library_range(matches)
        self.runtime_data = runtime_library_data(matches, self.exe)
        self.signatures = callee_signatures()
        self._call_sites: dict[tuple[int, int], dict] = {}
        self._thunks: dict[int, int] = {}

    def _patch(self, addr: int, data: bytes) -> None:
        for i, byte in enumerate(data):
            page = (addr + i) & ~(PAGE - 1)
            prot, raw = self.image_pages[page]
            off = addr + i - page
            self.image_pages[page] = (prot, raw[:off] + bytes([byte]) + raw[off + 1 :])

    def canonical(self, value: int) -> int:
        """The original's address for our copy of a function, vtable, global or string."""
        return self.recomp_to_orig.get(value, value)

    def fresh_page(self, gen: Generator, page: int) -> bytes:
        """What a page nobody wrote holds at the start of a run: generated, except where the
        original's C runtime keeps its own uninitialised state, which Windows zeroes."""
        lo, hi = self.runtime_data
        if page + PAGE <= lo or page >= hi:
            return gen.page(page)
        raw = bytearray(gen.page(page))
        raw[max(lo - page, 0) : min(hi - page, PAGE)] = bytes(min(hi - page, PAGE) - max(lo - page, 0))
        return bytes(raw)

    def call_sites(self, lo: int, hi: int) -> dict:
        """The call instructions of one function's code, by address."""
        if (lo, hi) not in self._call_sites:
            image = self.dll if self.in_dll(lo) else self.exe
            md = Cs(CS_ARCH_X86, CS_MODE_32)
            md.detail = True
            code = image.read(lo, hi - lo) or b""
            self._call_sites[lo, hi] = {i.address: i for i in md.disasm(code, lo) if i.mnemonic == "call"}
        return self._call_sites[lo, hi]

    def callee(self, target: int) -> int:
        """The original function a call target stands for. Our own copy of a function stands for
        its original. A resolver thunk is `mov reg, <original>; jmp reg`, or, where an argument
        has to be pushed again (a float), a short stub that ends in `mov reg, <original>; call reg`."""
        if not self.in_dll(target) or target in self.recomp_to_orig:
            return self.canonical(target)
        if target not in self._thunks:
            self._thunks[target] = target
            md = Cs(CS_ARCH_X86, CS_MODE_32)
            loaded: dict[str, int] = {}
            for insn in md.disasm(self.dll.read(target, 64) or b"", target):
                if insn.mnemonic == "mov" and insn.bytes[0] in range(0xB8, 0xC0):
                    loaded[insn.op_str.split(",")[0]] = struct.unpack_from("<I", insn.bytes, 1)[0]
                elif insn.mnemonic in ("jmp", "call") and insn.op_str in loaded:
                    if self.exe.is_code(loaded[insn.op_str]):
                        self._thunks[target] = loaded[insn.op_str]
                    break
                elif insn.mnemonic in ("ret", "jmp", "call", "int3"):
                    break
        return self._thunks[target]

    def in_runtime(self, addr: int) -> bool:
        """Whether an address is in the original's statically linked C runtime."""
        return self.runtime_range[0] <= addr < self.runtime_range[1]

    def in_dll(self, addr: int) -> bool:
        return self.dll.contains(addr)

    def can_change(self, page: int) -> bool:
        """Whether a page can differ after a run: generated memory, the stack, or the original's data."""
        if self.in_dll(page) or page in (GDT, TEB):
            return False
        if page in self.image_pages:
            return bool(self.image_pages[page][0] & UC_PROT_WRITE)
        return True


def callee_signatures() -> dict[int, tuple[bool, int]]:
    """For each game function declared in a *.func.hpp: whether it takes `this` in ecx, and how
    many bytes of arguments it takes on the stack (the fixed ones, for a variadic function)."""
    pattern = re.compile(
        r"MACRO_FUNCTION_RESOLVER\(\s*(.*?),\s*(?:true|false),\s*Address::SHC_3BB0A8C1_0x([0-9A-F]+)", re.S
    )
    signatures = {}
    for header in (ROOT / "src" / "OpenSHC").rglob("*.func.hpp"):
        for m in pattern.finditer(header.read_text(encoding="utf-8")):
            kind = m.group(1)
            split = kind.rfind("*)(")
            if split < 0:
                continue
            declarator = kind[kind.rfind("(", 0, split) : split]
            params, depth, current = [], 0, ""
            for ch in kind[split + 3 :]:
                if ch in "(<":
                    depth += 1
                elif ch in ")>":
                    if depth == 0:
                        break
                    depth -= 1
                if ch == "," and depth == 0:
                    params.append(current)
                    current = ""
                else:
                    current += ch
            params.append(current)
            size = 0
            for param in (p.strip() for p in params):
                if param in ("", "void"):
                    continue
                if param == "...":
                    break
                wide = re.search(r"\b(double|__int64|longlong|ulonglong|LONGLONG|ULONGLONG)\b", param)
                size += 8 if wide and "*" not in param and "&" not in param else 4
            this = "::" in declarator or "__fastcall" in declarator
            signatures[int(m.group(2), 16)] = (this, size)
    return signatures


def runtime_library_range(matches: list[dict]) -> tuple[int, int]:
    """Where the original's C runtime lies: the linker puts the library objects after the game's
    own, so it is the gap around the runtime functions OS.func.hpp names (memset among them)
    between the last game function before them and the first one after."""
    text = (OS_FUNCTIONS).read_text(encoding="utf-8")
    anchor = int(re.search(r"SHC_3BB0A8C1_0x([0-9A-F]+),\s*&OpenSHC::OS::_memset\)", text).group(1), 16)
    game = [
        (m["orig"], m["orig"] + (m["orig_size"] or m["recomp_size"] or 0))
        for m in matches
        if m["kind"] == "function" and (m["name"] or "").startswith("OpenSHC::") and "::OS::" not in m["name"]
    ]
    lo = max(end for start, end in game if start < anchor)
    hi = min(start for start, _ in game if start > anchor)
    return lo, hi


def runtime_library_data(matches: list[dict], exe: pe.Image) -> tuple[int, int]:
    """The original C runtime's uninitialised data: like its code, it follows the game's own, so
    it runs from the end of the last game global to the end of .data."""
    data = next(s for s in exe.sections if s.name == ".data")
    end = max(
        m["orig"] + (m["orig_size"] or m["recomp_size"] or 4)
        for m in matches
        if m["kind"] == "data" and data.va <= m["orig"] < data.va + data.virtual_size
    )
    return end, data.va + data.virtual_size


def import_argument_sizes(names: list[str]) -> dict[str, int | None]:
    """Bytes of arguments each import takes: from a decorated import name (`_BinkOpen@8`), or from
    the `_Name@N` symbols in the SDK's import libraries for the plain Windows names. An import that
    is in neither (a cdecl one, say) gets None: a run cannot step over it, so it stops there."""
    known: dict[str, int] = {}
    for lib in SDK_LIBS.glob("*.[Ll][Ii][Bb]"):
        for m in re.finditer(rb"\x00_([A-Za-z_][A-Za-z0-9_]*)@(\d+)\x00", lib.read_bytes()):
            known.setdefault(m.group(1).decode(), int(m.group(2)))
    sizes = {}
    for full in names:
        name = full.partition("!")[2]
        m = re.fullmatch(r"_?(\w+)@(\d+)", name)
        sizes[full] = int(m.group(2)) if m else known.get(name)
    return sizes


def unicorn_register(name: str) -> int:
    return getattr(unicorn.x86_const, f"UC_X86_REG_{name.upper()}")


def gdt_entry(base: int, limit: int, access: int, flags: int) -> bytes:
    return struct.pack(
        "<Q",
        (limit & 0xFFFF)
        | ((base & 0xFFFFFF) << 16)
        | (access << 40)
        | (((limit >> 16) & 0xF) << 48)
        | (flags << 52)
        | (((base >> 24) & 0xFF) << 56),
    )


def singleton_instances() -> dict[str, list[int]]:
    """Class name -> addresses of the game's global instances of it, from the Globals headers."""
    found: dict[str, list[int]] = {}
    pattern = re.compile(r"MACRO_STRUCT_RESOLVER\(\s*([\w:]+)\s*,\s*\w+\s*,\s*Address::SHC_3BB0A8C1_0x([0-9A-Fa-f]+)\)")
    for header in GLOBALS.glob("*.hpp"):
        m = pattern.search(header.read_text(encoding="utf-8", errors="replace"))
        if m:
            found.setdefault(m.group(1).split("::")[-1], []).append(int(m.group(2), 16))
    return found


def make_inputs(gen: Generator, func: Function, instances: dict[str, list[int]]) -> Inputs:
    seed = gen.seed
    words = [int(w) for w in gen.words(0x5EED0000 + seed, len(INPUT_REGS) + STACK_ARGS)]
    regs = {name: words[i] for i, (name, _) in enumerate(INPUT_REGS)}
    args = words[len(INPUT_REGS) :]
    if func.member:
        owner = func.name.split("::")[-2] if "::" in func.name else ""
        candidates = instances.get(owner, [])
        if candidates and seed % 2 == 0:
            regs["ecx"] = candidates[(seed // 2) % len(candidates)]
        else:
            regs["ecx"] = gen.pointer(0x7415)
    return Inputs(seed, regs, args)


class Run:
    """One execution of one side on one input."""

    def __init__(self, world: World, gen: Generator, entry: int, func_range: tuple[int, int], patch=None):
        self.world = world
        self.gen = gen
        self.entry = entry
        self.func_lo, self.func_hi = func_range
        self.fault: tuple | None = None
        self.unprotected: set[int] = set()  # read-only pages the function wrote to
        self.interrupt: int | None = None
        self.blocks: set[tuple[int, int]] = set()
        self.mapped: set[int] = set()
        self.generated = 0  # bytes of generated memory mapped so far
        self.jump_from: int | None = None
        self.fetch_fault: int | None = None
        self.calls: list[tuple] = []  # (callee, arguments) of every call compared, in order

        uc = Uc(UC_ARCH_X86, UC_MODE_32)
        self.uc = uc
        for start, prot, raw in world.image_regions:
            uc.mem_map(start, len(raw), prot)
            uc.mem_write(start, raw)
            self.mapped.update(range(start, start + len(raw), PAGE))
        if entry in world.redirects:
            uc.mem_write(entry, world.redirects[entry])
        if patch is not None:  # (address, bytes): a deliberate change, see mutation_check.py
            uc.mem_write(*patch)

        # The caller's frame and arguments above ENTRY_ESP start out as generated words, and so
        # does the function's own frame below it: a read of an uninitialised local then sees
        # different junk on the two sides, which is a real difference.
        uc.mem_map(STACK_BASE, STACK_TOP - STACK_BASE, UC_PROT_READ | UC_PROT_WRITE)
        uc.mem_write(STACK_BASE, gen.stack())
        self.mapped.update(range(STACK_BASE, STACK_TOP, PAGE))

        # fs points at a thread block whose exception chain is empty, which is all the SEH
        # prologues of either compiler need.
        uc.mem_map(GDT, PAGE, UC_PROT_READ | UC_PROT_WRITE)
        uc.mem_map(TEB, PAGE, UC_PROT_READ | UC_PROT_WRITE)
        table = b"\0" * 8 + gdt_entry(0, 0xFFFFF, 0x9A, 0xC) + gdt_entry(0, 0xFFFFF, 0x92, 0xC)
        table += gdt_entry(TEB, 0xFFF, 0x92, 0x4)
        uc.mem_write(GDT, table)
        uc.mem_write(TEB, struct.pack("<IIII", MASK, STACK_TOP, STACK_BASE, 0) + b"\0" * 8 + struct.pack("<I", TEB))
        uc.reg_write(UC_X86_REG_GDTR, (0, GDT, len(table) - 1, 0))
        uc.reg_write(UC_X86_REG_FS, 3 << 3)
        # Once a GDT is loaded every segment needs a descriptor in it: left at selector 0, ss
        # no longer addresses flat memory and every push, pop and ret goes astray.
        for reg in (UC_X86_REG_SS, UC_X86_REG_DS, UC_X86_REG_ES):
            uc.reg_write(reg, 2 << 3)

        # Unicorn's report of a fetch fault is unreliable (eip comes back as 0), so the places a
        # run is meant to stop are real code: int3, caught by the interrupt hook at a known address.
        stubs_size = (16 * len(world.stub_names) + PAGE - 1) & ~(PAGE - 1)
        uc.mem_map(IMPORT_STUBS, stubs_size, UC_PROT_READ | UC_PROT_EXEC)
        uc.mem_write(IMPORT_STUBS, INT3 * stubs_size)
        uc.mem_map(RETURN_SENTINEL, PAGE, UC_PROT_READ | UC_PROT_EXEC)
        uc.mem_write(RETURN_SENTINEL, INT3 * PAGE)
        for page in range(IMPORT_STUBS, IMPORT_STUBS + stubs_size, PAGE):
            self.mapped.add(page)
        self.mapped.add(RETURN_SENTINEL)

        # The hooks are this object's methods, so the emulator and the Run keep each other alive;
        # execute() removes them, or every run's memory would stay until the cycle collector ran.
        self.hooks = [
            uc.hook_add(UC_HOOK_MEM_READ_UNMAPPED | UC_HOOK_MEM_WRITE_UNMAPPED, self._on_unmapped),
            uc.hook_add(UC_HOOK_MEM_WRITE_PROT | UC_HOOK_MEM_READ_PROT, self._on_protected),
            uc.hook_add(UC_HOOK_INTR, self._on_interrupt),
            uc.hook_add(UC_HOOK_MEM_FETCH_UNMAPPED | UC_HOOK_MEM_FETCH_PROT, self._on_fetch),
            uc.hook_add(UC_HOOK_BLOCK, self._on_block, begin=func_range[0], end=func_range[1] - 1),
        ]
        for address, insn in world.call_sites(*func_range).items():
            self.hooks.append(uc.hook_add(UC_HOOK_CODE, self._on_call, insn, begin=address, end=address))

    def _on_unmapped(self, uc, access, address, size, value, data):  # pylint: disable=unused-argument
        # Generate a whole granule at once, minus any page already there (an image page, or
        # the start of the stack): fewer, larger regions keep unicorn fast.
        if self.generated >= MAX_GENERATED:
            # A loop following generated pointers can touch gigabytes before the instruction
            # budget ends it, and every page is kept for the comparison.
            uc.emu_stop()
            return False
        granule = address & ~(GRANULE - 1)
        run = []
        for p in range(granule, granule + GRANULE, PAGE):
            if p in self.mapped:
                self._map_generated(uc, run)
                run = []
            else:
                run.append(p)
        self._map_generated(uc, run)
        return True

    def _map_generated(self, uc, pages: list[int]) -> None:
        if not pages:
            return
        uc.mem_map(pages[0], PAGE * len(pages), UC_PROT_READ | UC_PROT_WRITE)
        uc.mem_write(pages[0], b"".join(self.world.fresh_page(self.gen, p) for p in pages))
        self.mapped.update(pages)
        self.generated += PAGE * len(pages)

    def _on_protected(self, uc, access, address, size, value, data):  # pylint: disable=unused-argument
        if access != UC_MEM_WRITE_PROT:
            self.fault = ("read-protected", address)
            return False
        # The compiler orders the stores of one block as it likes, so which of them faults first is
        # not behaviour. Let the write land, finish the block, and compare the page like any other.
        page = address & ~(PAGE - 1)
        prot = self.world.image_pages[page][0] if page in self.world.image_pages else UC_PROT_READ
        uc.mem_protect(page, PAGE, prot | UC_PROT_WRITE)
        self.unprotected.add(page)
        self.fault = ("write-protected",)
        uc.emu_stop()
        return True

    def _on_interrupt(self, uc, intno, data):  # pylint: disable=unused-argument
        self.interrupt = intno
        uc.emu_stop()

    def _on_fetch(self, uc, access, address, size, value, data):  # pylint: disable=unused-argument
        self.fetch_fault = address
        return False

    def _on_block(self, uc, address, size, data):  # pylint: disable=unused-argument
        self.blocks.add((address, size))

    def _on_call(self, uc, address, size, insn):  # pylint: disable=unused-argument
        # A call the function under test makes into another game function, with `this` and its
        # arguments. Calls into Windows are recorded at the stub; calls into the C runtime are
        # not compared, as the two sides link different ones and ours inlines some of it.
        op = insn.operands[0]
        if op.type == X86_OP_IMM:
            target = op.imm & MASK
        elif op.type == X86_OP_REG:
            target = uc.reg_read(unicorn_register(insn.reg_name(op.reg)))
        else:
            where = op.mem.disp
            if op.mem.base:
                where += uc.reg_read(unicorn_register(insn.reg_name(op.mem.base)))
            if op.mem.index:
                where += uc.reg_read(unicorn_register(insn.reg_name(op.mem.index))) * op.mem.scale
            try:
                target = struct.unpack("<I", uc.mem_read(where & MASK, 4))[0]
            except UcError:
                return  # the read itself faults, and the run stops there
        target = self.world.callee(target)
        if not self.world.exe.is_code(target) or self.world.in_runtime(target):
            return
        this, size = self.world.signatures.get(target, (False, 0))
        esp = uc.reg_read(UC_X86_REG_ESP)
        args = struct.unpack(f"<{size // 4}I", uc.mem_read(esp, size)) if size else ()
        if this:
            args = (uc.reg_read(UC_X86_REG_ECX),) + args
        self.calls.append((f"{target:#x}", tuple(self._argument(a) for a in args)))

    def _argument(self, value: int) -> int | str:
        """An argument as both sides should agree on it: a pointer into the function's own frame
        differs between the two compiles by design, and our copy of an original object stands for it."""
        if STACK_BASE <= value < ENTRY_ESP:
            return "local"
        return self.world.canonical(value)

    def execute(self, inputs: Inputs, budget: int) -> Outcome:
        uc = self.uc
        for name, reg in INPUT_REGS:
            uc.reg_write(reg, inputs.regs[name])
        uc.mem_write(ENTRY_ESP, struct.pack(f"<I{STACK_ARGS}I", RETURN_SENTINEL, *inputs.args))
        uc.reg_write(UC_X86_REG_ESP, ENTRY_ESP)
        uc.reg_write(UC_X86_REG_FPCW, 0x027F)  # what Windows gives a thread: 53-bit precision, all masked
        uc.reg_write(UC_X86_REG_FPSW, 0)
        uc.reg_write(UC_X86_REG_FPTAG, 0xFFFF)

        # Windows is not emulated. A call into it is recorded with its arguments and answered with a
        # generated value, and the run goes on; both sides must make the same calls in the same
        # order. Only an import whose argument size is unknown has to end the run.
        #
        # The two sides link different C runtimes - the game its own, our DLL VC8's - and those
        # make their own bookkeeping calls (GetLastError, TLS, the heap) inside a runtime function
        # such as atol. Those are not the function's behaviour, so a call made from runtime
        # library code is answered but not compared. Callees that are game functions run the
        # original's code on both sides, so their calls are compared like the function's own.
        calls = self.calls
        answered: dict[tuple[str, bool], int] = {}
        pc = self.entry
        stub_end = IMPORT_STUBS + 16 * len(self.world.stub_names)
        while True:
            error = None
            self.interrupt = None
            try:
                uc.emu_start(pc, RETURN_SENTINEL, count=budget)
            except UcError as e:
                error = e
            eip = uc.reg_read(UC_X86_REG_EIP)
            if not (self.interrupt == 3 and IMPORT_STUBS < eip <= stub_end):
                break
            name = self.world.stub_names[(eip - 1 - IMPORT_STUBS) // 16]
            size = self.world.import_arg_bytes.get(name)
            esp = uc.reg_read(UC_X86_REG_ESP)
            count = (size or 0) // 4
            ret, *args = struct.unpack(f"<{count + 1}I", uc.mem_read(esp, 4 * (count + 1)))
            runtime = self.world.in_runtime(ret) or (self.world.in_dll(ret) and not self.func_lo <= ret < self.func_hi)
            if not runtime:
                calls.append((name, tuple(self._argument(a) for a in args)))
            if size is None or len(calls) > MAX_IMPORT_CALLS:
                calls.append((name, "stopped: argument size unknown" if size is None else "stopped: too many calls"))
                break
            # the n-th call of a name gets the same answer on both sides, whatever came between
            nth = answered[name, runtime] = answered.get((name, runtime), 0) + 1
            key = 0xCA110000 + (zlib.crc32(name.encode()) & 0xFFFF) * 0x100 + nth + (0x80 if runtime else 0)
            uc.reg_write(UC_X86_REG_EAX, int(self.gen.words(key, 1)[0]))
            uc.reg_write(UC_X86_REG_ESP, esp + 4 + size)
            pc = ret

        if eip == RETURN_SENTINEL or self.interrupt == 3 and eip == RETURN_SENTINEL + 1:
            stop: tuple = ("ret",)
        elif self.interrupt == 3 and IMPORT_STUBS < eip <= stub_end:
            stop = ("import", calls[-1][0], calls[-1][1])
        elif self.fault is not None:
            stop = ("fault",) + self.fault
        elif self.interrupt is not None:
            stop = ("interrupt", self.interrupt)
        elif self.fetch_fault is not None:
            # a call through a pointer that leads nowhere: the target, `this` and the first
            # arguments, which a call leaves above its return address
            esp = uc.reg_read(UC_X86_REG_ESP)
            ret, *args = struct.unpack("<5I", uc.mem_read(esp, 20))
            self.jump_from = ret
            stop = ("jump", self.fetch_fault, self._argument(uc.reg_read(UC_X86_REG_ECX)),
                    tuple(self._argument(a) for a in args))
        elif self.generated >= MAX_GENERATED:
            stop = ("timeout",)
        elif error is not None:
            stop = ("cpu", str(error))
        else:
            stop = ("timeout",)

        regs = {name: uc.reg_read(reg) for name, reg in INPUT_REGS + (("esp", UC_X86_REG_ESP),)}
        fpsw = uc.reg_read(UC_X86_REG_FPSW)
        top = (fpsw >> 11) & 7
        st0 = uc.reg_read(UC_X86_REG_FP0 + top)
        pages = {
            page: bytes(uc.mem_read(page, PAGE))
            for page in self.mapped
            if self.world.can_change(page) or page in self.unprotected
        }
        for hook in self.hooks:
            uc.hook_del(hook)
        self.hooks = []
        self.uc = None
        return Outcome(stop, regs, st0, top, pages, self.blocks, calls)


def initial_page(world: World, gen: Generator, page: int) -> bytes:
    if page in world.image_pages:
        return world.image_pages[page][1]
    if STACK_BASE <= page < STACK_TOP:
        return gen.stack()[page - STACK_BASE : page - STACK_BASE + PAGE]
    return world.fresh_page(gen, page)


def same_value(world: World, orig: int, ours: int) -> bool:
    """Equal, or our copy of the same function, vtable, global or string."""
    return orig == world.canonical(ours)


def canonical_pointers(world: World, pa: bytes, pb: bytes) -> bytes:
    """Our page with each pointer to one of our copies replaced by the original's address, where
    the original's page holds exactly that. A packed struct can keep a pointer at any alignment
    (the title string of an OPENFILENAME at 0x0123fe1a), so every offset around a difference is
    tried, not only the aligned words."""
    wa = np.frombuffer(pa, dtype="<u4")
    wb = np.frombuffer(pb, dtype="<u4")
    out = bytearray(pb)
    for i in np.nonzero(wa != wb)[0]:
        for off in range(max(4 * int(i) - 3, 0), min(4 * int(i) + 4, PAGE - 3)):
            value = int.from_bytes(pb[off : off + 4], "little")
            orig = world.canonical(value)
            if orig != value and pa[off : off + 4] == orig.to_bytes(4, "little"):
                out[off : off + 4] = pa[off : off + 4]
    return bytes(out)


def compare(world: World, gen: Generator, func: Function, a: Outcome, b: Outcome, inputs: Inputs) -> list[str]:
    differences = []
    if a.calls != b.calls:
        k = next((i for i, (x, y) in enumerate(zip(a.calls, b.calls)) if x != y), min(len(a.calls), len(b.calls)))
        first_a = a.calls[k] if k < len(a.calls) else "nothing"
        first_b = b.calls[k] if k < len(b.calls) else "nothing"
        return [f"Windows call {k + 1} differs: original {first_a}, ours {first_b}"]
    if a.stop != b.stop:
        return [f"stops differently: original {describe(a.stop)}, ours {describe(b.stop)}"]

    if a.stop[0] == "ret":
        returns = func.returns
        if returns.get("eax") and not same_value(world, a.regs["eax"], b.regs["eax"]):
            differences.append(f"eax {a.regs['eax']:#x} vs {b.regs['eax']:#x}")
        if returns.get("edx") and a.regs["edx"] != b.regs["edx"]:
            differences.append(f"edx {a.regs['edx']:#x} vs {b.regs['edx']:#x}")
        if returns.get("st0") and (a.st0, a.fpu_top) != (b.st0, b.fpu_top):
            differences.append(f"st0 {a.st0} vs {b.st0}")
        if a.regs["esp"] != b.regs["esp"]:
            differences.append(f"esp after return {a.regs['esp']:#x} vs {b.regs['esp']:#x}")
        for name, _ in CALLEE_SAVED:
            if b.regs[name] != inputs.regs[name] and a.regs[name] == inputs.regs[name]:
                differences.append(f"{name} not restored")

    for page in sorted(set(a.pages) | set(b.pages)):
        # a page of the DLL is here only because a stray write landed on it
        if STACK_BASE <= page < ENTRY_ESP or page in (GDT, TEB):
            continue
        pa = a.pages.get(page) or initial_page(world, gen, page)
        pb = b.pages.get(page) or initial_page(world, gen, page)
        if pa == pb:
            continue
        pb = canonical_pointers(world, pa, pb)
        wa = np.frombuffer(pa, dtype="<u4")
        wb = np.frombuffer(pb, dtype="<u4")
        for i in np.nonzero(wa != wb)[0]:
            addr = page + 4 * int(i)
            if ENTRY_ESP < addr <= ENTRY_ESP + 4 * STACK_ARGS:
                continue  # the parameters belong to the callee, which may reuse them as scratch
            if not same_value(world, int(wa[i]), int(wb[i])):
                differences.append(f"memory {addr:#010x}: {int(wa[i]):#x} vs {int(wb[i]):#x}")
                if len(differences) > 12:
                    return differences
    return differences


def describe(stop: tuple) -> str:
    kind = stop[0]
    if kind == "import":
        return f"calls {stop[1]} ({stop[2]})"
    if kind == "jump":
        return f"calls non-code {stop[1]:#x} (this {stop[2]}, args {stop[3]})"
    if kind == "fault":
        # a write to read-only memory completes its block, so it has no single address
        return f"{stop[1]} fault" + (f" at {stop[2]:#x}" if len(stop) > 2 else "")
    if kind == "interrupt":
        return f"interrupt {stop[1]}"
    return " ".join(str(x) for x in stop)


def comparison_constants(world: World, start: int, size: int) -> np.ndarray:
    """The immediates the original compares, masks or offsets its values against, and the values
    either side of each, so that generated memory takes both arms of its tests more often."""
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    found = set()
    for insn in md.disasm(world.exe.read(start, size) or b"", start):
        if insn.mnemonic not in ("cmp", "test", "sub", "add", "and"):
            continue
        for op in insn.operands:
            if op.type == X86_OP_IMM and not world.exe.contains(op.imm & MASK):
                for v in (op.imm - 1, op.imm, op.imm + 1):
                    found.add(v & MASK)
    return np.array(sorted(found), dtype=np.uint32)


def instruction_addresses(world: World, start: int, size: int) -> list[int]:
    image = world.exe if world.exe.contains(start) else world.dll
    code = image.read(start, size) or b""
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    return [insn.address for insn in md.disasm(code, start)]


def coverage(addresses: list[int], blocks: set[tuple[int, int]]) -> float:
    if not addresses:
        return 0.0
    spans = sorted(blocks)
    hit = 0
    for addr in addresses:
        if any(s <= addr < s + n for s, n in spans):
            hit += 1
    return hit / len(addresses)


def test_function(
    world: World, func: Function, inputs_count: int, budget: int, instances, patch=None, keep_blocks=False
) -> dict:
    orig_insns = instruction_addresses(world, func.orig, func.orig_size)
    dictionary = comparison_constants(world, func.orig, func.orig_size)
    ours_insns = instruction_addresses(world, func.recomp, func.recomp_size)
    orig_blocks: set = set()
    ours_blocks: set = set()
    stops: dict[str, int] = {}
    divergences = []
    started = time.time()
    for seed in range(inputs_count):
        gen = Generator(seed, dictionary)
        inputs = make_inputs(gen, func, instances)
        a = Run(world, gen, func.orig, (func.orig, func.orig + func.orig_size)).execute(inputs, budget)
        b = Run(world, gen, func.recomp, (func.recomp, func.recomp + func.recomp_size), patch).execute(inputs, budget)
        if a.stop == ("timeout",) and b.stop != ("timeout",) or b.stop == ("timeout",) and a.stop != ("timeout",):
            # one side may just be slower; give both four times the budget before calling it
            a = Run(world, gen, func.orig, (func.orig, func.orig + func.orig_size)).execute(inputs, budget * 4)
            b = Run(world, gen, func.recomp, (func.recomp, func.recomp + func.recomp_size), patch).execute(
                inputs, budget * 4
            )
        orig_blocks |= a.blocks
        ours_blocks |= b.blocks
        stops[a.stop[0]] = stops.get(a.stop[0], 0) + 1
        if a.stop == b.stop == ("timeout",):
            continue
        diff = compare(world, gen, func, a, b, inputs)
        if diff:
            divergences.append({"input": seed, "profile": gen.profile, "differences": diff})
    result = {
        "orig": f"{func.orig:#x}",
        "name": func.name,
        "score": func.score,
        "inputs": inputs_count,
        "diverging_inputs": len(divergences),
        "stops": stops,
        "orig_coverage": round(coverage(orig_insns, orig_blocks), 3),
        "ours_coverage": round(coverage(ours_insns, ours_blocks), 3),
        "first_divergences": divergences[:3],
        "seconds": round(time.time() - started, 1),
    }
    if keep_blocks:
        result["ours_blocks"] = sorted(ours_blocks)
    return result


def read_status(path: Path) -> dict[int, tuple[float, str]]:
    status = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        parts = [p.strip() for p in line.split("|")]
        if len(parts) >= 3 and parts[0].startswith("SHC_3BB0A8C1_0x") and parts[2] != "Pending":
            status[int(parts[0].rsplit("0x", 1)[1], 16)] = (float(parts[1].rstrip("%")), parts[2])
    return status


def is_member(symbol: str | None) -> bool:
    """A non-static member function: its decorated name carries a cv qualifier for `this`."""
    if not symbol or not symbol.startswith("?"):
        return False
    end = symbol.find("@@")
    return end >= 0 and symbol[end + 2 : end + 3] in tuple("ABEFIJMNQRUV")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("matches", help="matches.json written by export_matches.py")
    parser.add_argument("--status", default=str(STATUS), help="status file listing each function's score")
    parser.add_argument("--below", type=float, default=100.0, help="test functions scored below this percentage")
    parser.add_argument("--functions", help="comma-separated original addresses to test instead")
    parser.add_argument("--pilot", type=int, help="test only N functions spread evenly over the score range")
    parser.add_argument("--inputs", type=int, default=64, help="inputs per function")
    parser.add_argument("--budget", type=int, default=2_000_000, help="instructions per run before it counts as a timeout")
    parser.add_argument("--out", default="behavior-diff.jsonl")
    parser.add_argument("--original", default=str(ORIGINAL), help="the original executable")
    parser.add_argument("--dll", default=str(DLL), help="our DLL, built with every resolver off")
    parser.add_argument("-j", "--jobs", type=int, default=None, help="functions tested at once (default: one per core)")
    args = parser.parse_args()

    matches = json.loads(Path(args.matches).read_text(encoding="utf-8"))
    by_orig = {m["orig"]: m for m in matches if m["kind"] == "function"}
    # reccmp has no sizes for the original's functions; the next known function bounds each one
    starts = sorted(by_orig)
    following = dict(zip(starts, starts[1:]))
    status = read_status(Path(args.status))

    if args.functions:
        wanted = [int(a, 16) for a in args.functions.split(",")]
    else:
        wanted = sorted((a for a, (pct, _) in status.items() if pct < args.below), key=lambda a: status[a][0])
    if args.pilot and len(wanted) > args.pilot:
        step = len(wanted) / args.pilot
        wanted = [wanted[int(i * step)] for i in range(args.pilot)]

    functions = []
    for addr in wanted:
        m = by_orig.get(addr)
        if m is None or not m.get("recomp"):
            print(f"{addr:#x}: no recompiled match, skipped", file=sys.stderr)
            continue
        if not (m["name"] or "").startswith("OpenSHC::"):
            print(f"{addr:#x}: {m['name']} is runtime library code, skipped", file=sys.stderr)
            continue
        functions.append(
            Function(
                orig=addr,
                recomp=m["recomp"],
                name=m["name"] or f"{addr:#x}",
                orig_size=m["orig_size"] or min(following.get(addr, addr + 0x1000) - addr, 0x4000),
                recomp_size=m["recomp_size"] or m["orig_size"] or 0x1000,
                returns=m.get("returns") or {"eax": True, "edx": True, "st0": False},
                member=is_member(m.get("symbol")),
                score=status.get(addr, (None, ""))[0],
            )
        )

    setup = (args.matches, args.original, args.dll, args.inputs, args.budget)
    with open(args.out, "w", encoding="utf-8") as out, ProcessPoolExecutor(
        args.jobs, initializer=_worker_init, initargs=setup
    ) as pool:
        for done in as_completed([pool.submit(_worker_test, f) for f in functions]):
            result = done.result()
            out.write(json.dumps(result) + "\n")
            out.flush()
            verdict = "same" if not result["diverging_inputs"] else f"DIFFERS on {result['diverging_inputs']}"
            print(
                f"{result['orig']} {result['score']:5.1f}% {verdict:16} cover {result['orig_coverage']:.0%}/"
                f"{result['ours_coverage']:.0%} {result['stops']} {result['name']}",
                flush=True,
            )
    return 0


_WORKER: dict = {}


def _worker_init(matches_path: str, original: str, dll: str, inputs: int, budget: int) -> None:
    matches = json.loads(Path(matches_path).read_text(encoding="utf-8"))
    _WORKER.update(world=World(matches, Path(original), Path(dll)), instances=singleton_instances(),
                   inputs=inputs, budget=budget)


def _worker_test(func: Function) -> dict:
    return test_function(_WORKER["world"], func, _WORKER["inputs"], _WORKER["budget"], _WORKER["instances"])


if __name__ == "__main__":
    raise SystemExit(main())
