# findBuildingAccessPoint (0x004A8860)

- Score: **79.7%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp`

## Status line

building pointer adds base (add r,G), registers rotated (building/yOffset/height); vanishing tests found by the sweep

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Pointer-free form (2026-12-24)

79.7 -> 88.4; the unit compile is the original's code with ebx and ebp swapped.

- Every building field through `DAT_BuildingsState.buildings[buildingID]` (no `building` pointer) gives the
  original's `[ebx + G]` addressing, but then the global `DAT_TempXOffset` (key 62) takes ebp before the
  building offset (`c18`, key 51) and is read from a register. One of the two vanishing tests now compares a
  building field (`widthOrHeight == 87654321`); the offset's key rises above the global's and the global is read
  from memory again (`color_probe.py --uses`).
- The declaration order of the eight locals at the top came from a hill climb over permutations
  (`tools/compiler-internals/order_climb.py SRC VARIANT FIRSTLINE N OUTDIR`: every swap and every move of one line, scored by
  sd.py rows with stack offsets): x, y, validCount, size, foundation height, unit area, unit owner.

Left: yOffset (`c38`, key 106) is served before the building offset (`c19`, key 63) and takes ebx; the
original has the offset in ebx and yOffset in ebp. More vanishing tests on building fields (four arms, or both
tests on fields) did not move the offset's key; both tests on fields break the code.
