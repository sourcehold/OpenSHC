# The order of the imports

The import address table (IAT) at the start of `.rdata` has a slot for each of the 184 functions the game imports, and
every call of one names the address of its slot. So the order of the slots shows up in `.rdata` and all over `.text`.
The `Original` preset has all of them where the original has them. This page explains how the linker comes to that
order, and what the build does to get the original's.

## How the linker decides it

`LINK 8.00.50727.762` collects a contribution for each import it takes from an import library, in the order it takes
them, together with each DLL's terminator. Then it sorts them with the C runtime's `qsort`, and compares only the
**names of the DLLs**. `qsort` is not stable: imports of the same DLL do not keep the order they came in, but end up
in an order that depends on the position of every entry. It is a fixed shuffle, the same for the same input, but one
import more or less anywhere in the link can move many others, also those of other DLLs.

The shuffle includes imports that are not in the exe. `/OPT:REF` drops functions that nothing calls, and imports only
those used, but the linker has already taken their imports from the libraries by then, and sorts them along. The slots
are left out afterwards. So the original's order still holds traces of code that is not in the exe.

`/include` of an import's symbol makes the linker take it earlier. That gives most slots their place but never all,
because the shuffle depends on the imports the exe does not have too.

## What the original had

With our code linked in the original's order and no `/include` for imports, simulating the sort shows which entries are
missing. Three unused functions account for all of them:

| Certain | Not known | In OpenSHC |
| --- | --- | --- |
| A call of `_chdir`: the linker took it from the runtime behind `_write` and in front of `_invalid_parameter_noinfo`. It brings its own KERNEL32 imports and runtime functions with it. | What else the function did | `src/OpenSHC/OS/UnusedImports.cpp` |
| An import of a DLL that is not among the exe's, from a library between `ole32.lib` and `binkw32.lib`. That leaves `OLEAUT32.dll`. | Which import | the same file, with `SysFreeString` as a stand-in |
| An import of `USER32.dll` that is not among the exe's, taken between those of `GetDC` and `GetCursorPos` | Which import | `src/OpenSHC/UI/Drawing/UnusedUser32Call.cpp`, with `ShowCursor` as a stand-in |

Only the name of the DLL counts for the sort, so any import of the same DLL gives the same result, and the exe cannot
tell which one it was.

The two files are empty except in the `Original` preset, which defines `OPENSHC_ORIGINAL_LAYOUT`. Their place in
`cmake/openshc-sources.txt` matters, and so does the split of the runtime functions between `OS.cpp` and
`OSAfterWrite.cpp`: the linker reads all `/include` directives of an object before the object's own references, so
`_chdir` can only come between two of them when they are in different files.

## The other shuffle: identical functions

The linker uses the same `qsort` when it folds identical functions (`/OPT:ICF`). It sorts all functions of the link,
also the ones `/OPT:REF` drops, by whether they are referenced, their number of relocations, their size and checksums,
and keeps the first of the identical ones. Which copy that is decides where the code lies.

Again every function in the link has an influence, so any change of the code can change the choice. The build prints a
list of wrong copies when that happens. `cmake/icf-padding.txt` holds the numbers of unused functions that bring the
original's choice back and where they go in the link. `cmake/check-icf-order.py --search` tries other numbers for the
first place; [versions.md](versions.md) describes the search that finds places and numbers by replaying the sort.
