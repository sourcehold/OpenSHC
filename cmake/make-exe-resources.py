"""Write the resources of OpenSHC.exe into a .res file for its linker.

    python cmake/make-exe-resources.py OUT_RES ICON [ORIGINAL_EXE]
    python cmake/make-exe-resources.py OUT_RES --original ORIGINAL_EXE

Called by CMakeLists.txt when OpenSHC.exe is built. ICON (an .ico file) becomes the icon group 101, which Explorer shows
for the exe and WinMain gives the game window. The game loads other resources from its own module too, for example the
static cursors 104, 105 and 114 in MouseState::loadAndSetCursor, so when ORIGINAL_EXE is given its resources are copied
as well. They are read from the original executable in _original at build time instead of being committed.

Of the original's resources all are copied but its icons, which ICON replaces, and its manifest, which the linker
writes for us (with the same contents). --original keeps the original's icons too, so that the .rsrc section becomes the
original's; the Original preset uses it. The .res file has the layout rc.exe writes: an empty first entry, then per
resource a header (data size, header size, type, name, flags, language) and the data, each padded to a DWORD. OUT_RES is
only rewritten when its contents change.
"""
import os
import struct
import sys

RT_CURSOR = 1
RT_ICON = 3
RT_GROUP_ICON = 14
RT_MANIFEST = 24
# MOVEABLE | PURE | DISCARDABLE, and MOVEABLE | DISCARDABLE for the images, as rc.exe sets them
FLAGS_DEFAULT = 0x1030
FLAGS_IMAGE = 0x1010
ICON_GROUP = 101
LANGUAGE = 1033  # en-US, the language of the original's resources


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


def icon_entries(path):
    """The RT_ICON entries and the RT_GROUP_ICON entry for the .ico file at PATH, as group ICON_GROUP."""
    with open(path, 'rb') as f:
        data = f.read()
    reserved, kind, count = struct.unpack_from('<HHH', data, 0)
    if reserved != 0 or kind != 1:
        raise ValueError('%s is not an .ico file' % path)
    images = []
    group = struct.pack('<HHH', 0, 1, count)
    for i in range(count):
        width, height, colors, zero, planes, bits, size, offset = struct.unpack_from('<BBBBHHII', data, 6 + 16 * i)
        # a group entry is a directory entry with the image's resource id in place of its file offset
        group += struct.pack('<BBBBHHIH', width, height, colors, zero, planes, bits, size, i + 1)
        images.append(entry(RT_ICON, i + 1, LANGUAGE, FLAGS_IMAGE, data[offset:offset + size]))
    return images + [entry(RT_GROUP_ICON, ICON_GROUP, LANGUAGE, FLAGS_DEFAULT, group)]


def main(argv):
    if len(argv) not in (3, 4):
        sys.exit(__doc__)
    skipped = [RT_MANIFEST]
    if argv[2] == '--original':
        if len(argv) != 4:
            sys.exit(__doc__)
        entries = []
    else:
        entries = icon_entries(argv[2])
        skipped += [RT_ICON, RT_GROUP_ICON]
    copied = 0
    if len(argv) == 4:
        for type_id, name, language, payload in resources(Image(argv[3])):
            if type_id in skipped:
                continue
            flags = FLAGS_IMAGE if type_id in (RT_CURSOR, RT_ICON) else FLAGS_DEFAULT
            entries.append(entry(type_id, name, language, flags, payload))
            copied += 1
    blob = entry(0, 0, 0, 0, b'') + b''.join(entries)
    if os.path.exists(argv[1]):
        with open(argv[1], 'rb') as f:
            if f.read() == blob:
                return
    with open(argv[1], 'wb') as f:
        f.write(blob)
    sources = ['the icon from %s' % argv[2]] if argv[2] != '--original' else []
    if copied:
        sources.append('%d resources from %s' % (copied, argv[3]))
    print('make-exe-resources: ' + ' and '.join(sources))


if __name__ == '__main__':
    main(sys.argv)
