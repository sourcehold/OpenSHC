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
