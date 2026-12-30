# Stronghold Crusader Extreme

`Stronghold_Crusader_Extreme.exe` is the same build of the game as `Stronghold Crusader.exe`, linked by the same
linker about two hours later, with 10000 units instead of 2500 and some extra features and menus. Most functions have
the same instructions in both; they differ in the addresses of the data and of the functions they call, and where an
array grew, in its size. So the code in `src` is meant to build both, and reccmp measures both.

## Markers and reccmp/functions-extreme.csv

The sources carry the original's markers only. reccmp's `STRONGHOLDCRUSADEREXTREME` target pairs through
`reccmp/functions-extreme.csv` (a `data_sources` entry in `reccmp/exe/reccmp-project.yml`): each row is an address in
Extreme with the decorated name our build gives the item there, and in its `original` column the address in the
original, which reccmp ignores and `cmake/generate-openshc-sources.py --extreme` orders the sources by.

`tools/extreme/make_reccmp_csv.py` writes it from the linker maps of two byte for byte builds, Original and
ExtremeOriginal: each marker is named by the symbol the Original build has at its address, and that symbol's address
in the ExtremeOriginal build is its address in Extreme. Run it again when markers are added:

```sh
python tools/extreme/make_reccmp_csv.py build-Original/EXE/OpenSHC.map build-ExtremeOriginal/EXE/OpenSHC.map \
    > reccmp/functions-extreme.csv
```

What the CSV cannot name keeps a marker for Extreme (above the original's, where there is one):

```cpp
// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1BA0
void AICState::loadExtremeTrailCsv()
```

That is code and data only Extreme has, and runtime data without a symbol in the map. `--check` lists the Extreme
markers the CSV names otherwise, and `--redundant` those it names the same, which can go.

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

- `tools/extreme/make_reccmp_csv.py` writes `reccmp/functions-extreme.csv` (above) once both presets build byte for
  byte.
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
| `unit-groups.txt` | translation units that only Extreme has |
| `unit-order.txt` | Extreme's copy of `cmake/unit-order.txt`: two members of a unit lie in another order |
| `unit-padding.txt` | the padding in front of members whose register choices differ in Extreme |
| `link-symbol-order.txt` | Extreme's copy of `cmake/link-symbol-order.txt`: the runtime's stack probe comes earlier |
| `icf-order.txt` | the copies of folded functions Extreme keeps, other ones than the original's in six places |
| `icf-padding.txt` | the padding that makes the linker keep them, and where its object goes in the link |

Where `cmake/extreme` has a file, the preset takes it instead of the one in `cmake`; the other files of `cmake` hold
for both.

## Which copy the linker keeps

When the linker folds identical functions, it sorts every function of the link with an unstable sort and keeps the
first copy of each (see `cmake/check-icf-order.py`). A number of unreferenced padding functions changes that order.
For the original a number alone is enough, but no number gives every copy Extreme keeps while the padding object is
linked last. Its object contributes no code, so it can go anywhere in the link, and its place changes the sort too:
a `before SOURCE` line in `icf-padding.txt` puts it in front of that source. The place and the number were found by
replaying the linker's sort for many places and numbers, and a link with them keeps every copy Extreme keeps.

Both games were built from one code base, and it shows in the folds: an empty function that Extreme keeps at
0x00402AE0 is the update function of entity type 16 (`Entities::UpdateEntityType16`), which the original has as well
and folds into `Global::DoNothing`. Not everything fits that, though: declaring Extreme's trail loader
(`AICState::loadExtremeTrailCsv`) in the original's `AICState` changes the code of two of the original's functions,
so the original's code did not declare it, and it stays in `#ifdef OPENSHC_EXTREME`.
