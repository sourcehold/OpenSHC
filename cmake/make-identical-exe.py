"""Write a copy of the Original preset's exe that is byte for byte the original executable.

    python cmake/make-identical-exe.py [--extreme] [--layout cmake/versions/GAME-LANGUAGE] EXE ORIGINAL_EXE OUT_EXE

The target OpenSHC.exe.identical of the Original preset calls it, and with --extreme that of the ExtremeOriginal preset,
whose ORIGINAL_EXE is Stronghold_Crusader_Extreme.exe. The linker gives EXE the original's sections, but the
file's header tells when and from which objects an exe was made. This script replaces what it says by the original's:

- the build date;
- the Rich header, the linker's list of the tools that made the objects, with the number of objects of each. The
  original is made of other source files than ours, so linking cannot give its numbers;
- the checksum, which covers the whole file.

So the header of OUT_EXE describes the original's build, not ours. The date and the tools are below; the rest is
computed, and nothing is copied from ORIGINAL_EXE. That is only compared with the result: when they differ, the script
names the parts that do, writes no file and fails.

The language versions (--layout, docs/wiki/versions.md) were linked on other days from other numbers of objects. Seven of
the eight have the same list of tools; Extreme Chinese has one import library less.
"""
import os
import struct
import sys

BUILD_DATE = 0x5AAF93BD  # March 2018
BUILD_DATE_EXTREME = 0x5AAFAD64  # Crusader Extreme, linked a few hours later; its Rich header is the same
# The language versions, by the folder of their layout files
BUILD_DATES = {
    'crusader-chinese': 0x5AAFAE54,
    'crusader-japanese': 0x5AAFAE81,
    'crusader-russian': 0x5F4E348B,  # September 2020
    'crusader-ukrainian': 0x5AAFAEF7,
    'extreme-chinese': 0x5AAFAA29,
    'extreme-japanese': 0x5AAFAC96,
    'extreme-russian': 0x5F4E326F,  # September 2020
    'extreme-ukrainian': 0x5AAFAD2C,
}

# The Rich header's entries in the original's order: product id, build, number of objects
# (tools/compiler-internals/rich_header.py names the products)
TOOLS = [
    (0x7e, 50327, 1),
    (0x7d, 50727, 38),
    (0x6d, 50727, 170),
    (0x30, 9044, 1),
    (0x00, 0, 3),
    (0x04, 8447, 48),
    (0x5d, 4035, 27),
    (0x01, 0, 149),
    (0x69, 2067, 15),
    (0x5f, 4035, 18),
    (0x6e, 50727, 100),
    (0x7c, 50727, 1),
    (0x78, 50727, 1),
]
# The numbers of objects that the language versions have instead
TOOLS_LOCALIZED = {0x7e: 2, 0x7d: 37, 0x6d: 171, 0x5d: 25, 0x01: 139, 0x69: 32, 0x5f: 35, 0x6e: 103}
TOOLS_EXTREME_CHINESE = dict(TOOLS_LOCALIZED)
TOOLS_EXTREME_CHINESE.update({0x69: 31, 0x5f: 34})

DOS_SIZE = 0x80  # the DOS header and stub, in front of the Rich header
PE_OFFSET_FIELD = 0x3c  # the DOS header's field with that offset
# Offsets from the PE header
SECTION_COUNT = 6
DATE = 8
CHECKSUM = 88
SECTION_TABLE = 248
SECTION_ENTRY_SIZE = 40


def rotate_left(value, count):
    count &= 31
    return (value << count | value >> (32 - count)) & 0xffffffff


def tools(version):
    """The Rich header's entries of the exe of `version` (None: the English ones)."""
    counts = {None: {}, 'extreme-chinese': TOOLS_EXTREME_CHINESE}.get(version, TOOLS_LOCALIZED)
    return [(product, build, counts.get(product, count)) for product, build, count in TOOLS]


def rich_header(dos, entries):
    """The Rich header that follows the DOS header `dos`, and the zeros up to the PE header."""
    # The key is a checksum of the DOS header, without the PE header's offset, and of the entries.
    key = DOS_SIZE
    for i, byte in enumerate(dos):
        if not PE_OFFSET_FIELD <= i < PE_OFFSET_FIELD + 4:
            key += rotate_left(byte, i)
    for product, build, count in entries:
        key += rotate_left(product << 16 | build, count)
    key &= 0xffffffff
    words = [struct.unpack('<I', b'DanS')[0], 0, 0, 0]
    for product, build, count in entries:
        words += [product << 16 | build, count]
    rich = struct.pack('<%dI' % len(words), *[word ^ key for word in words]) + b'Rich' + struct.pack('<I', key)
    # the linker leaves 8 to 24 bytes free behind it, depending on the key
    return rich.ljust(32 + 8 * (len(entries) + (key >> 5) % 3), b'\0')


def checksum(data):
    """The checksum of an exe whose checksum field is 0."""
    total = sum(struct.unpack('<%dH' % (len(data) // 2), data))
    while total >> 16:
        total = (total & 0xffff) + (total >> 16)
    return total + len(data)


def parts(data):
    """(name, start, end) in the file of the header and each section."""
    pe = struct.unpack_from('<I', data, PE_OFFSET_FIELD)[0]
    sections = []
    for i in range(struct.unpack_from('<H', data, pe + SECTION_COUNT)[0]):
        entry = pe + SECTION_TABLE + SECTION_ENTRY_SIZE * i
        size, start = struct.unpack_from('<II', data, entry + 16)
        sections.append((data[entry:entry + 8].rstrip(b'\0').decode(), start, start + size))
    return [('header', 0, sections[0][1])] + sections


def make_identical(data, build_date, entries):
    pe = struct.unpack_from('<I', data, PE_OFFSET_FIELD)[0]
    section_count = struct.unpack_from('<H', data, pe + SECTION_COUNT)[0]
    header_end = parts(data)[0][2]
    pe_header = bytearray(data[pe:pe + SECTION_TABLE + SECTION_ENTRY_SIZE * section_count])
    struct.pack_into('<I', pe_header, DATE, build_date)
    struct.pack_into('<I', pe_header, CHECKSUM, 0)
    dos = bytearray(data[:DOS_SIZE])
    rich = rich_header(dos, entries)
    new_pe = len(dos) + len(rich)
    struct.pack_into('<I', dos, PE_OFFSET_FIELD, new_pe)
    header = bytes(dos) + rich + bytes(pe_header)
    result = bytearray(header.ljust(header_end, b'\0') + data[header_end:])
    struct.pack_into('<I', result, new_pe + CHECKSUM, checksum(result))
    return bytes(result)


def main():
    args = sys.argv[1:]
    extreme = '--extreme' in args
    if extreme:
        args.remove('--extreme')
    version = None
    if '--layout' in args:
        i = args.index('--layout')
        version = os.path.basename(os.path.normpath(args[i + 1]))
        del args[i:i + 2]
    if len(args) != 3:
        sys.exit(__doc__)
    exe_path, original_path, out_path = args
    if os.path.exists(out_path):
        os.remove(out_path)
    with open(exe_path, 'rb') as f:
        build_date = BUILD_DATE_EXTREME if extreme else BUILD_DATE
        result = make_identical(f.read(), BUILD_DATES[version] if version else build_date, tools(version))
    with open(original_path, 'rb') as f:
        original = f.read()
    if result != original:
        differ = []
        if len(result) != len(original):
            differ.append(('size', '%d bytes instead of %d' % (len(result), len(original))))
        for name, start, end in parts(original):
            count = sum(a != b for a, b in zip(result[start:end], original[start:end]))
            if count:
                differ.append((name, '%s: %d bytes differ' % (name, count)))
        print('make-identical-exe: the result is not identical to %s:' % original_path)
        for name, text in differ:
            print('  ' + text)
        sys.exit(1)
    with open(out_path, 'wb') as f:
        f.write(result)
    print('make-identical-exe: %s is byte for byte the original' % out_path)


if __name__ == '__main__':
    main()
