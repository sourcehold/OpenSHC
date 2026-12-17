"""Copy the original executable's resources into a .res file for the exe's linker.

    python cmake/extract-original-resources.py ORIGINAL_EXE OUT_RES

Called by CMakeLists.txt when OpenSHC.exe is built. The game loads some of its resources from its own module, for
example the static cursors 104, 105 and 114 in MouseState::loadAndSetCursor, so the exe needs them as well. They are
read from the original executable in _original at build time instead of being committed.

Every resource is copied except the manifest, which the linker writes for us. The .res file has the layout rc.exe
writes: an empty first entry, then per resource a header (data size, header size, type, name, flags, language) and
the data, each padded to a DWORD. OUT_RES is only rewritten when its contents change.
"""
import os
import struct
import sys

RT_CURSOR = 1
RT_ICON = 3
RT_MANIFEST = 24
# MOVEABLE | PURE | DISCARDABLE, and MOVEABLE | DISCARDABLE for the images, as rc.exe sets them
FLAGS_DEFAULT = 0x1030
FLAGS_IMAGE = 0x1010


class Image:
    def __init__(self, path):
        with open(path, 'rb') as f:
            self.data = f.read()
        pe = struct.unpack_from('<I', self.data, 0x3c)[0]
        if self.data[pe:pe + 4] != b'PE\0\0':
            raise ValueError('%s is not a PE file' % path)
        section_count = struct.unpack_from('<H', self.data, pe + 6)[0]
        optional_size = struct.unpack_from('<H', self.data, pe + 20)[0]
        optional = pe + 24
        # data directory 2 of a PE32 optional header
        self.resource_rva = struct.unpack_from('<I', self.data, optional + 96 + 2 * 8)[0]
        self.sections = [struct.unpack_from('<8xIIII', self.data, optional + optional_size + i * 40)
                         for i in range(section_count)]

    def offset(self, rva):
        for virtual_size, virtual_address, raw_size, raw_offset in self.sections:
            if virtual_address <= rva < virtual_address + max(virtual_size, raw_size):
                return rva - virtual_address + raw_offset
        raise ValueError('RVA 0x%x is in no section' % rva)


def resources(image):
    """[(type, name, language, data)] in directory order; type and name are an int id or a str."""
    if not image.resource_rva:
        return []
    base = image.offset(image.resource_rva)
    data = image.data

    def entries(directory):
        named, numbered = struct.unpack_from('<HH', data, directory + 12)
        for i in range(named + numbered):
            key, value = struct.unpack_from('<II', data, directory + 16 + 8 * i)
            if key & 0x80000000:
                at = base + (key & 0x7fffffff)
                length = struct.unpack_from('<H', data, at)[0]
                key = data[at + 2:at + 2 + 2 * length].decode('utf-16-le')
            yield key, value

    out = []
    for type_id, type_ptr in entries(base):
        for name, name_ptr in entries(base + (type_ptr & 0x7fffffff)):
            for language, entry in entries(base + (name_ptr & 0x7fffffff)):
                rva, size = struct.unpack_from('<II', data, base + entry)
                start = image.offset(rva)
                out.append((type_id, name, language, data[start:start + size]))
    return out


def name_or_id(value):
    if isinstance(value, int):
        return struct.pack('<HH', 0xffff, value)
    return value.encode('utf-16-le') + b'\0\0'


def pad(blob):
    return blob + b'\0' * (-len(blob) % 4)


def entry(type_id, name, language, flags, payload):
    names = pad(name_or_id(type_id) + name_or_id(name))
    tail = struct.pack('<IHHII', 0, flags, language, 0, 0)
    header = struct.pack('<II', len(payload), 8 + len(names) + len(tail)) + names + tail
    return header + pad(payload)


def main(argv):
    if len(argv) != 3:
        sys.exit(__doc__)
    image = Image(argv[1])
    blob = entry(0, 0, 0, 0, b'')
    count = 0
    for type_id, name, language, payload in resources(image):
        if type_id == RT_MANIFEST:
            continue
        flags = FLAGS_IMAGE if type_id in (RT_CURSOR, RT_ICON) else FLAGS_DEFAULT
        blob += entry(type_id, name, language, flags, payload)
        count += 1
    if os.path.exists(argv[2]):
        with open(argv[2], 'rb') as f:
            if f.read() == blob:
                return
    with open(argv[2], 'wb') as f:
        f.write(blob)
    print('extract-original-resources: %d resources from %s' % (count, argv[1]))


if __name__ == '__main__':
    main(sys.argv)
