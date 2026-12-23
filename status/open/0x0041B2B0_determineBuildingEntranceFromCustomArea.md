# determineBuildingEntranceFromCustomArea (0x0041B2B0)

- Score: **98.2%**
- Source: `src/OpenSHC/Map/Buildings/BuildingsState/determineBuildingEntranceFromCustomArea.cpp`

## Status line

tile sum reassociated

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/determineBuildingEntranceFromCustomArea.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/determineBuildingEntranceFromCustomArea.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/determineBuildingEntranceFromCustomArea.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_entr`)

The only difference, three times (lines 72, 103, 142): the tile sum. Original: row value, `sub edx, edi`
(param_3), `add edx, ecx` (x), `add edx, [xOffset]`. Ours: row value, `add` x, `sub` param_3, `add` xOffset.
Stack slots, registers and everything else are equal (side by side with `-s`).

`tuple_dump.py --at codegen`: the sum is already `row + convert(x)` then `- param_3` before lowering, and the
sign extension of x is created in front of the row load. The order is the optimizer's canonical order of the
operands, not the source's: fourteen spellings give the same code (every association and operand order, the
sum without the `tileX` local, split over two or three statements, x through a named local, extra casts,
tileX computed before tileY). A volatile read of x breaks the function (344 instructions).

Open: what ranks param_3 in front of the converted x in the original. In the row sum (`y - param_3 + yOffset`)
both sides have the converted value first.
