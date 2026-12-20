# Recreated Dependencies

This folder contains headers and library files for dependencies of the original game that we do not possess the sources for.

To archive this, the following approaches are used:

### Header Files

The header files are created using reverse engineering and general research, since the general type information is lost.
The files may not contain a mapping for all functions available. The goal is to provide them at least for all functions used by the game.

### Library Files

The import libraries are Microsoft short-format libraries, made with `make-import-lib.py` from an export list:

`python make-import-lib.py binkw32.exports binkw32.dll lib/binkw32.lib`  
`python make-import-lib.py Mss32.exports mss32.dll lib/Mss32.lib`

An export list has one line per export, `<hint> <name>`, with the name as the DLL exports it. The hint is the name's
index in the DLL's export name table; the original's import table holds the same hints. `Mss32.exports` is the export
name table of the game's Mss32.dll (`dumpbin /exports`). The binkw32.dll in a game folder with UCP installed is UCP's
loader, so `binkw32.exports` lists the exports of the original binkw32.dll in name order.

The script runs the toolchain's lib.exe, so `MSVC1400-SP1` needs to be present.

Earlier versions were made with MinGW's gendef and dlltool. dlltool writes long-format members, in which each import
carries its jmp thunk and its address table entry in one object: the exe got a thunk for every import, and the
linker's /OPT:REF dropped the address tables while the import descriptors stayed.

### pklib

The game links the PKWARE Data Compression Library 1.11 for Win32 (`crc32_pklib`, `implode`, `explode`). The
original's copy was built with Visual C++ 2.0 (cl 9.00) and `/O2`:

- Its three objects have no `@comp.id` symbol, which only objects from before Visual C++ 5.0 lack; the Rich header
  counts them as three entries with id 0.
- Of the compilers from Visual C++ 2.0 to 8.0, only 2.0 gives `crc32_pklib`, `explode`, `DecodeDist` and
  `GenDecodeTabs` as the original has them (2.1 to 4.2 give another `explode` and `GenDecodeTabs`, 5.0 and later
  differ throughout). `/O2` matches; `/Ox` differs by one instruction, `/O1` and `/G5` by more.
- Each object has its functions 16-byte aligned and in definition order, the public function first, which is what
  Visual C++ 2.0 gives: every function gets its own 16-byte aligned section.

`pklib/` holds the sources, which are Ladislav Zezula's pklib (`dependencies/pklib`, MIT license) rewritten so that
Visual C++ 2.0 gives the original's code. Each object has its own tables and copyright string, as in the original's
data; the tables are public, with the file's name in front (`implode_DistBits`), so that reccmp can pair them. The
helper functions are public too, because the objects carry no debug information and reccmp pairs only public symbols.
Visual C++ 2.0 chooses registers, operand order and the stack layout partly by how many symbols the file has declared
before a function, so the files declare unused `padN_*` externs in front of some functions. `pklib/pklib.h` is
`dependencies/pklib/pklib.h` without the table declarations; the game itself includes `dependencies/pklib/pklib.h`.

Every function has the original's size and offset. Three still differ in a few instructions: `WriteCmpData` and
`FindRep` compare some operands the other way round, and `SortBuffer` places a `lea` and its last loop compare
elsewhere. No source form or pad count tried gives the original's form for these.

`lib/pklib.lib` is built with:

`python make-pklib.py <Visual C++ 2.0 folder>`

The folder is a Visual C++ 2.0 installation (the one holding `bin/cl.exe` and `bin/lib.exe`). The build of the game
only links `lib/pklib.lib` and needs no old compiler.
