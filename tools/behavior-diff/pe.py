"""Just enough of the PE format to place an x86 image in an emulator: sections and imports."""

import struct
from dataclasses import dataclass, field

SCN_EXECUTE = 0x20000000
SCN_WRITE = 0x80000000


@dataclass
class Section:
    name: str
    va: int  # absolute address
    virtual_size: int
    data: bytes  # raw bytes from the file, at most virtual_size long
    characteristics: int

    @property
    def executable(self) -> bool:
        return bool(self.characteristics & SCN_EXECUTE)

    @property
    def writable(self) -> bool:
        return bool(self.characteristics & SCN_WRITE)


@dataclass
class Image:
    path: str
    base: int
    size: int
    headers: bytes
    sections: list[Section]
    # absolute address of each import address table slot -> "module!name" (or "module!#ordinal")
    imports: dict[int, str] = field(default_factory=dict)

    def contains(self, addr: int) -> bool:
        return self.base <= addr < self.base + self.size

    def section_at(self, addr: int) -> Section | None:
        for s in self.sections:
            if s.va <= addr < s.va + max(s.virtual_size, len(s.data)):
                return s
        return None

    def read(self, addr: int, size: int) -> bytes | None:
        """File contents at an absolute address, or None outside the raw data."""
        s = self.section_at(addr)
        if s is None or addr + size > s.va + len(s.data):
            return None
        return s.data[addr - s.va : addr - s.va + size]

    def is_code(self, addr: int) -> bool:
        s = self.section_at(addr)
        return s is not None and s.executable


def _u16(data: bytes, off: int) -> int:
    return struct.unpack_from("<H", data, off)[0]


def _u32(data: bytes, off: int) -> int:
    return struct.unpack_from("<I", data, off)[0]


def load(path: str) -> Image:
    with open(path, "rb") as f:
        data = f.read()
    pe = _u32(data, 0x3C)
    if data[pe : pe + 4] != b"PE\0\0":
        raise ValueError(f"{path}: not a PE file")
    section_count = _u16(data, pe + 6)
    optional_size = _u16(data, pe + 20)
    opt = pe + 24
    if _u16(data, opt) != 0x10B:
        raise ValueError(f"{path}: not a 32-bit image")
    base = _u32(data, opt + 28)
    size = _u32(data, opt + 56)
    headers_size = _u32(data, opt + 60)
    import_rva = _u32(data, opt + 96 + 8)

    sections = []
    table = opt + optional_size
    for i in range(section_count):
        o = table + 40 * i
        name = data[o : o + 8].rstrip(b"\0").decode("ascii", "replace")
        virtual_size, rva, raw_size, raw_ptr = struct.unpack_from("<IIII", data, o + 8)
        characteristics = _u32(data, o + 36)
        raw = data[raw_ptr : raw_ptr + min(raw_size, virtual_size or raw_size)]
        sections.append(Section(name, base + rva, virtual_size or raw_size, raw, characteristics))

    image = Image(path, base, size, data[:headers_size], sections)
    if import_rva:
        _read_imports(image, base + import_rva)
    return image


def _read_imports(image: Image, descriptor: int) -> None:
    def u32(addr: int) -> int:
        raw = image.read(addr, 4)
        return 0 if raw is None else _u32(raw, 0)

    def cstr(addr: int) -> str:
        out = bytearray()
        while True:
            raw = image.read(addr + len(out), 1)
            if not raw or raw == b"\0":
                return out.decode("ascii", "replace")
            out += raw

    while True:
        lookup_rva, _, _, name_rva, iat_rva = (u32(descriptor + 4 * k) for k in range(5))
        if not name_rva:
            return
        module = cstr(image.base + name_rva).lower()
        lookup = image.base + (lookup_rva or iat_rva)
        slot = image.base + iat_rva
        while True:
            entry = u32(lookup)
            if not entry:
                break
            if entry & 0x80000000:
                image.imports[slot] = f"{module}!#{entry & 0xFFFF}"
            else:
                image.imports[slot] = f"{module}!{cstr(image.base + entry + 2)}"
            lookup += 4
            slot += 4
        descriptor += 20
