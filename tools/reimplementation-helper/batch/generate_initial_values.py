"""Write the original's initial values of globals as C++ aggregate initializers, or check them.

usage (with the reccmp venv's Python, after an OpenSHC.exe build):
  reccmp/exe/.venv/Scripts/python.exe generate_initial_values.py write NAME...
  reccmp/exe/.venv/Scripts/python.exe generate_initial_values.py check NAME...

`write` reads each global's bytes from the original's image and its type from build-RelWithDebInfo/EXE/OpenSHC.pdb,
then writes src/OpenSHC/Globals/NAME.cpp with the definition and an initializer, and removes the plain definition
from Globals.cpp. Nested braces follow the type; enum values are cast to their enum; a NUL-terminated char array
becomes a string literal; trailing zeros are left out. A pointer becomes the function or global the original points
at (`&OpenSHC::...`, through a member path when it points inside one), or a string literal when it points at a string.
A value the type cannot hold exactly (a pointer it cannot resolve, a bitfield, data outside every member) is reported
and the global is skipped. clang-format the written files afterwards.

`check` compares the bytes of NAME in the built OpenSHC.exe with the original's. Pointer fields are compared only as
zero against nonzero, since the addresses necessarily differ.
"""

import json
import math
import re
import struct
import sys
from pathlib import Path

from reccmp.cvdump import Cvdump
from reccmp.cvdump.cvinfo import CvdumpTypeKey
from reccmp.cvdump.types import get_primitive

ROOT = Path(__file__).resolve().parents[3]
ORIGINAL = ROOT / "_original/Stronghold Crusader.exe"
BUILD = ROOT / "build-RelWithDebInfo/EXE"
GLOBALS_DIR = ROOT / "src/OpenSHC/Globals"

# Several markers share these addresses; reccmp keeps one that cannot be named as a value (a destructor), so name
# the function the tables mean.
FUNCTION_OVERRIDES = {0x469F10: "OpenSHC::Global::DoNothing"}


class Image:
    def __init__(self, path):
        self.data = path.read_bytes()
        pe = struct.unpack_from("<I", self.data, 0x3C)[0]
        count = struct.unpack_from("<H", self.data, pe + 6)[0]
        optional = struct.unpack_from("<H", self.data, pe + 20)[0]
        self.base = struct.unpack_from("<I", self.data, pe + 24 + 28)[0]
        self.sections = []
        for i in range(count):
            o = pe + 24 + optional + 40 * i
            name = self.data[o:o + 8].rstrip(b"\0").decode()
            vsize, va, rsize, raw = struct.unpack_from("<IIII", self.data, o + 8)
            self.sections.append((name, self.base + va, vsize, rsize, raw))

    def initialized(self, name):
        """The address range of a section's bytes in the file, without the zero-filled rest."""
        return next((va, va + min(vsize, rsize)) for n, va, vsize, rsize, _ in self.sections if n == name)

    def read(self, address, size):
        for _, va, vsize, rsize, raw in self.sections:
            if va <= address < va + vsize:
                offset = address - va
                b = self.data[raw + offset:raw + min(offset + size, rsize)] if offset < rsize else b""
                return b + b"\0" * (size - len(b))
        raise KeyError(hex(address))


class Problem(Exception):
    pass


class Types:
    MEMBER_RE = re.compile(
        r"list\[\d+\] = LF_MEMBER, \w+, type = ([^,]*), offset = (?:\(LF_\w+\) )?(\d+)\s+member name = '([^']*)'")

    def __init__(self, parser):
        self.parser = parser.types
        self.globals = {g.name: g for g in parser.globals}
        self._members = {}

    def get(self, key):
        return self.parser.from_key(key)

    def resolve(self, key):
        while not key.is_scalar():
            o = self.get(key)
            if o.get("is_forward_ref"):
                key = o.get("udt") or o.get("modifies")
            elif o["type"] == "LF_MODIFIER":
                key = o["modifies"]
            else:
                break
        return key

    def sizeof(self, key, _unparsed=set()):
        # reccmp reports a leaf it cannot parse each time it is asked, so ask once
        if key in _unparsed:
            raise KeyError(key)
        try:
            return self._sizeof(key)
        except KeyError:
            _unparsed.add(key)
            raise

    def _sizeof(self, key):
        key = self.resolve(key)
        if key.is_scalar():
            return get_primitive(key).size
        o = self.get(key)
        if o["type"] == "LF_POINTER":
            return 4
        if o["type"] == "LF_ENUM":
            return self.sizeof(o["underlying_type"])
        return o["size"]

    def _field_list(self, key):
        # reccmp's own member list misses the offsets cvdump prints as "(LF_USHORT) 32844", so read the leaf text
        text = self.parser._raw[key][0]
        if "LF_BCLASS" in text or "LF_VBCLASS" in text or "LF_VFUNCTAB" in text:
            raise Problem("field list 0x%x has a base class or a vtable" % key)
        out = [(int(o), n, CvdumpTypeKey.from_str(t.strip())) for t, o, n in self.MEMBER_RE.findall(text)]
        for index in re.findall(r"LF_INDEX, Type Index = (0x\w+)", text):
            out += self._field_list(CvdumpTypeKey(int(index, 16)))
        return out

    def members(self, key):
        if key not in self._members:
            # by offset only: a union's members share one, and the first declared is the one an initializer sets
            fields = self._field_list(self.get(key)["field_list_type"])
            self._members[key] = sorted(fields, key=lambda m: m[0])
        return self._members[key]

    def path_at(self, key, offset):
        """The member path (".a[2].b") that starts at byte OFFSET of KEY, or None."""
        if offset == 0:
            return ""
        key = self.resolve(key)
        if key.is_scalar():
            return None
        o = self.get(key)
        if o["type"] == "LF_ARRAY":
            size = self.sizeof(o["array_type"])
            sub = self.path_at(o["array_type"], offset % size)
            return None if sub is None else "[%d]%s" % (offset // size, sub)
        if o["type"] in ("LF_STRUCTURE", "LF_CLASS"):
            for m_offset, name, m_type in self.members(key):
                try:
                    size = self.sizeof(m_type)
                except KeyError:
                    continue
                if m_offset <= offset < m_offset + size:
                    sub = self.path_at(m_type, offset - m_offset)
                    return None if sub is None else ".%s%s" % (name, sub)
        return None

    def pointer_offsets(self, key, _memo={}):
        key = self.resolve(key)
        if key not in _memo:
            out = []
            if key.is_scalar():
                out = [0] if key >= 0x400 else []
            else:
                o = self.get(key)
                if o["type"] == "LF_POINTER":
                    out = [0]
                elif o["type"] == "LF_ARRAY":
                    size = self.sizeof(o["array_type"])
                    inner = self.pointer_offsets(o["array_type"])
                    out = [i * size + x for i in range(o["size"] // size) for x in inner]
                elif o["type"] in ("LF_STRUCTURE", "LF_CLASS", "LF_UNION"):
                    for m_offset, _, m_type in self.members(key):
                        out += [m_offset + x for x in self.pointer_offsets(m_type)]
            _memo[key] = sorted(set(out))
        return _memo[key]


CHARS = {0x10, 0x20, 0x68, 0x69, 0x70}


def cstring(b):
    if b"\0" not in b:
        return None
    s, rest = b.split(b"\0", 1)
    if rest.strip(b"\0") or not s or any(c < 0x20 or c > 0x7E for c in s):
        return None
    return '"%s"' % s.decode("ascii").replace("\\", "\\\\").replace('"', '\\"')


def float_literal(v, single):
    if math.isnan(v) or math.isinf(v):
        raise Problem("non-finite float")
    if single:
        for digits in range(6, 10):
            s = "%.*g" % (digits, v)
            if struct.unpack("<f", struct.pack("<f", float(s)))[0] == v:
                break
    else:
        s = repr(v)
    if "e" not in s and "." not in s:
        s += ".0"
    return s + ("f" if single else "")


class Generator:
    def __init__(self, types, original, functions, globals_by_address):
        self.types = types
        self.original = original
        self.functions = functions
        self.globals = globals_by_address
        self.ranges = sorted((a, types.sizeof(types.globals[n].type), n)
                             for a, n in globals_by_address.items() if n in types.globals)
        self.strings = [original.initialized(".rdata"), original.initialized(".data")]
        self.problems = []

    def pointer(self, v, path):
        if v in self.functions:
            return "&" + self.functions[v]
        if v in self.globals:
            return "&" + self.globals[v]
        # Inside a global before as a string: a zero byte in .data reads as "", and a literal would point at a copy
        # (DAT_MapDefinedData's map section 1078 is DAT_BlendingDefinedData.PlayerSlotUnitColor, which starts zeroed).
        for base, size, name in self.ranges:
            if base <= v < base + size:
                sub = self.types.path_at(self.types.globals[name].type, v - base)
                if sub is not None:
                    return "&%s%s" % (name, sub)
        if any(lo <= v < hi for lo, hi in self.strings):
            text = self.original.read(v, 512)
            s = cstring(text.split(b"\0", 1)[0] + b"\0")
            if s or text[0] == 0:
                return s or '""'
        self.problems.append("%s: pointer 0x%08X" % (path, v))
        return "0"

    def zero(self, key):
        t = self.types
        key = t.resolve(key)
        if key.is_scalar():
            return "0"
        o = t.get(key)
        if o["type"] == "LF_POINTER":
            return "0"
        if o["type"] == "LF_ENUM":
            return "(%s)0" % o["name"]
        if o["type"] == "LF_ARRAY":
            return "{ %s }" % self.zero(o["array_type"])
        return "{ %s }" % self.zero(t.members(key)[0][2])

    def union_first_type(self, name):
        """The declared type of a union's first member, from its header: the PDB has no typedef names."""
        namespace, base = name.rsplit("::", 1)
        text = (ROOT / "src" / (name.replace("::", "/") + ".hpp")).read_text()
        body = text[text.index("union %s {" % base):]
        m = re.search(r"^\s*([\w:]+\s*\*+)\s*\w+;", body[body.index("{") + 1:], re.M)
        typ = m.group(1).replace(" ", "")
        return typ if "::" in typ else "%s::%s" % (namespace, typ)

    def emit(self, key, b, path, top=False):
        """(initializer, is_zero) for B as a value of KEY."""
        t = self.types
        key = t.resolve(key)
        if not b.strip(b"\0"):
            return self.zero(key), True
        if key.is_scalar():
            primitive = get_primitive(key)
            if primitive.pointer is not None or key >= 0x400:
                return self.pointer(struct.unpack("<I", b)[0], path), False
            v = struct.unpack("<" + primitive.fmt, b)[0]
            if primitive.fmt in "fd":
                return float_literal(v, primitive.fmt == "f"), False
            if primitive.fmt == "?":
                return ("true" if v else "false"), False
            return str(v[0] if isinstance(v, bytes) else v), False
        o = t.get(key)
        kind = o["type"]
        if kind == "LF_POINTER":
            return self.pointer(struct.unpack("<I", b)[0], path), False
        if kind == "LF_ENUM":
            if "<unnamed" in o["name"]:
                raise Problem("%s: unnamed enum" % path)
            return "(%s)%d" % (o["name"], struct.unpack("<i", b)[0]), False
        if kind == "LF_BITFIELD":
            raise Problem("%s: bitfield" % path)
        if kind == "LF_ARRAY":
            element = o["array_type"]
            size = t.sizeof(element)
            if t.resolve(element) in CHARS:
                s = cstring(b)
                if s:
                    return s, False
            items = [self.emit(element, b[i * size:(i + 1) * size], "%s[%d]" % (path, i))
                     for i in range(o["size"] // size)]
            while items and items[-1][1]:
                items.pop()
            return "{ " + ", ".join(x for x, _ in items) + " }", False
        if kind not in ("LF_STRUCTURE", "LF_CLASS", "LF_UNION"):
            raise Problem("%s: unhandled %s" % (path, kind))
        members = t.members(key)
        if kind == "LF_UNION":
            members = members[:1]
            if b[t.sizeof(members[0][2]):].strip(b"\0"):
                raise Problem("%s: union data beyond its first member" % path)
        covered = bytearray(len(b))
        out = []
        last = -1
        for m_offset, name, m_type in members:
            if m_offset <= last:
                raise Problem("%s: overlapping members at 0x%x (%s)" % (path, m_offset, name))
            last = m_offset
            size = t.sizeof(m_type)
            covered[m_offset:m_offset + size] = b"\1" * size
            out.append(self.emit(m_type, b[m_offset:m_offset + size], "%s.%s" % (path, name)) + (name,))
        if any(b[i] and not covered[i] for i in range(len(b))):
            raise Problem("%s: nonzero bytes outside every member" % path)
        if kind == "LF_UNION" and out[0][0].startswith("&"):
            # only the first member can be initialized; give the function the type it has there
            out[0] = ("(%s)%s" % (self.union_first_type(o["name"]), out[0][0]),) + out[0][1:]
        while out and out[-1][1]:
            out.pop()
        if top:
            return "{\n" + "\n".join("    %s, // %s" % (x, n) for x, _, n in out) + "\n}", False
        return "{ " + ", ".join(x for x, _, _ in out) + " }", False


def load():
    parser = Cvdump(str(BUILD / "OpenSHC.pdb")).globals().types().run()
    types = Types(parser)
    globals_by_address = {}
    for header in GLOBALS_DIR.glob("*.hpp"):
        m = re.search(r"// GLOBAL: STRONGHOLDCRUSADER 0x([0-9A-Fa-f]+)\s*\n// (OpenSHC::\w+)", header.read_text())
        if m:
            globals_by_address[int(m.group(1), 16)] = m.group(2)
    functions = {int(e["address"], 16): e["name"]
                 for e in json.loads((ROOT / "reccmp/exe/diff.json").read_text())["data"]
                 if e.get("type") == 1 and e.get("recomp")}
    functions.update(FUNCTION_OVERRIDES)
    return types, globals_by_address, functions


def write(names, types, globals_by_address, functions):
    original = Image(ORIGINAL)
    generator = Generator(types, original, functions, globals_by_address)
    address_of = dict((n, a) for a, n in globals_by_address.items())
    globals_cpp = GLOBALS_DIR / "Globals.cpp"
    defs = globals_cpp.read_text()
    for name in names:
        full = "OpenSHC::" + name
        key = types.globals[full].type
        generator.problems = []
        try:
            text, _ = generator.emit(key, original.read(address_of[full], types.sizeof(key)), name, top=True)
            if generator.problems:
                raise Problem("; ".join(generator.problems[:5]))
        except Problem as e:
            print("skipped %s: %s" % (name, e))
            continue
        m = re.search(r"^(\S[^\n;]*?) %s;\n" % name, defs, re.M)
        if m is not None:
            defs = defs[:m.start()] + defs[m.end():]
            defs = defs.replace('#include "OpenSHC/Globals/%s.hpp"\n' % name, "")
        else:
            # Written before: regenerate it with the type of its definition there.
            existing = GLOBALS_DIR / ("%s.cpp" % name)
            m = existing.exists() and re.search(r"^(\S[^\n;=]*?) %s = " % name, existing.read_text(), re.M)
            if not m:
                print("skipped %s: no plain definition in Globals.cpp or %s.cpp" % (name, name))
                continue
        headers = set()
        for ref in re.findall(r"&OpenSHC::([A-Za-z_0-9:]+)", text):
            scope = ref.rsplit("::", 1)
            headers.add("OpenSHC/Globals/%s.hpp" % ref if len(scope) == 1
                        else "OpenSHC/%s.hpp" % scope[0].replace("::", "/"))
        lines = ['#include "OpenSHC/Globals/%s.hpp"' % name, ""]
        if headers:
            lines += ['#include "%s"' % h for h in sorted(headers)] + [""]
        lines += ["namespace OpenSHC {", "", "// The original's initial values, taken from its .data.",
                  "%s %s = %s;" % (m.group(1), name, text), "", "} // namespace OpenSHC", ""]
        (GLOBALS_DIR / ("%s.cpp" % name)).write_text("\n".join(lines), newline="\n")
        print("wrote %s.cpp" % name)
    globals_cpp.write_text(defs, newline="")


def check(names, types, globals_by_address):
    original = Image(ORIGINAL)
    ours = Image(BUILD / "OpenSHC.exe")
    address_of = dict((n, a) for a, n in globals_by_address.items())
    differing = 0
    for name in names:
        entry = types.globals["OpenSHC::" + name]
        size = types.sizeof(entry.type)
        theirs = original.read(address_of["OpenSHC::" + name], size)
        _, va, _, _, _ = ours.sections[entry.section - 1]
        mine = ours.read(va + entry.offset, size)
        skip = bytearray(size)
        pointers = 0
        for p in types.pointer_offsets(entry.type):
            skip[p:p + 4] = b"\1\1\1\1"
            pointers += (theirs[p:p + 4] != b"\0" * 4) != (mine[p:p + 4] != b"\0" * 4)
        values = sum(1 for i in range(size) if not skip[i] and theirs[i] != mine[i])
        differing += values + pointers
        print("%-40s %s" % (name, "same" if not values and not pointers
                            else "%d bytes and %d pointers differ" % (values, pointers)))
    print("%d differences" % differing)
    return differing


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ("write", "check"):
        sys.exit(__doc__)
    types, globals_by_address, functions = load()
    if sys.argv[1] == "write":
        write(sys.argv[2:], types, globals_by_address, functions)
    else:
        sys.exit(1 if check(sys.argv[2:], types, globals_by_address) else 0)


if __name__ == "__main__":
    main()
