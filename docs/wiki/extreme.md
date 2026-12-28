# Stronghold Crusader Extreme

`Stronghold_Crusader_Extreme.exe` is the same build of the game as `Stronghold Crusader.exe`, linked by the same
linker about two hours later, with 10000 units instead of 2500 and some extra features and menus. Most functions have
the same instructions in both; they differ in the addresses of the data and of the functions they call, and where an
array grew, in its size. So the code in `src` is meant to build both, and reccmp measures both.

## Markers

Each item that reccmp pairs carries a marker for each exe, the Extreme one above the original's:

```cpp
// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005162C0
// FUNCTION: STRONGHOLDCRUSADER 0x00515F40
TileMapState::TileMapState()
```

The original's marker stays next to what it marks, which the scripts in `cmake/` and `tools/` expect. An item without
an Extreme marker has not been found in Extreme.

## Where the addresses come from

`tools/extreme/address_map.py` pairs each function and global of the original with its address in Extreme and writes
`tools/extreme/address-map.tsv`. It compares the instructions of both exes, with addresses and constants allowed to
differ, and checks the result against the calls and the function pointers between them and against the order the
linker gave both exes. Each row says how the address was found:

| kind | meaning |
| --- | --- |
| identical | the same bytes |
| addresses | the same instructions, other addresses in them |
| constants | the same instructions, other constants too (often a unit count or an array size) |
| called | found through calls and function pointers |
| position | found by its place between its neighbours |
| inside | a marker inside a function, placed by the shift of that function |
| uncertain | a guess, not used |
| missing | not found: the function changed too much, or Extreme does not have it |

For globals: referenced (both exes use the address at the same place in a function), between (placed by the shift of
the globals around it), inside (inside a mapped global), string and string-search (found by its content),
bytes-differ (placed, but the bytes are not the same).

Then:

- `tools/extreme/add_markers.py` writes the Extreme markers. It can run again after the map changes.
- `tools/extreme/map_data_source.py reccmp/float-literals.csv reccmp/float-literals-extreme.csv` writes reccmp's
  constants of Extreme.
- In Ghidra, `tools/extreme/ExportSymbols.java` exports the names of a program (the input of `address_map.py`), and
  `tools/extreme/ApplyAddressMap.java` names the functions and globals of Extreme after the original's. It leaves
  signatures and types alone, since the unit limit changed the size of several of them.

## Building

The `Extreme` preset is a RelWithDebInfo build with `OPENSHC_EXTREME` defined, in `build-Extreme`; reccmp's
`STRONGHOLDCRUSADEREXTREME` target compares it with `_original/Stronghold_Crusader_Extreme.exe`. Code that differs
between the two exes goes in `#ifdef OPENSHC_EXTREME`.

The `ExtremeOriginal` preset is Extreme's `Original` preset: a Release build without the compatibility changes, in
`build-ExtremeOriginal`, laid out like `Stronghold_Crusader_Extreme.exe`. Its target `OpenSHC.exe.identical` writes
`OpenSHC.identical.exe`, which is byte for byte Extreme (`cmake/make-identical-exe.py --extreme`: the header gets
Extreme's build date; the Rich header is the original's). The files that lay it out are in `cmake/extreme`:

| file | what it is |
| --- | --- |
| `openshc-sources.txt` | the sources in Extreme's address order (`cmake/generate-openshc-sources.py --extreme`) |
| `data-order.txt` | the globals in Extreme's address order (`tools/extreme/make_data_order.py`) |
| `icf-order.txt` | the copies of folded functions Extreme keeps, other ones than the original's in five places |
| `icf-padding.txt` | the padding that makes the linker keep them (`cmake/check-icf-order.py --extreme --search`) |

The other files of `cmake` hold for both.
