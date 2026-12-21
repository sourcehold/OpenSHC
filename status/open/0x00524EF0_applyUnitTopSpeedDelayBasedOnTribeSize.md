# applyUnitTopSpeedDelayBasedOnTribeSize (0x00524EF0)

- Score: **94.2%**
- Source: `src/OpenSHC/Map/Units/TribesState/applyUnitTopSpeedDelayBasedOnTribeSize.cpp`

## Status line

Asm differs: the next pair's unitID is read volatile after the other three pair values, so it is loaded before the test and becomes a register candidate as in the original (plain, dop2_Codegen sinks it into the swap arm as a 16-bit copy and the bubble-sort counter takes ebx); left: the volatile read loads 16 bits and widens (mov bx / movsx ebx, bx) where the original loads with movsx, which also shifts the loop padding

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/applyUnitTopSpeedDelayBasedOnTribeSize.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/applyUnitTopSpeedDelayBasedOnTribeSize.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/applyUnitTopSpeedDelayBasedOnTribeSize.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
