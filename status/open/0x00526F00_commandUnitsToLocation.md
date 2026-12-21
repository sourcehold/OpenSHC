# commandUnitsToLocation (0x00526F00)

- Score: **98.4%**
- Source: `src/OpenSHC/Map/Units/TribesState/commandUnitsToLocation.cpp`

## Status line

98.4 with OPENSHC_FUNCTION_VISIBILITY_UNITS on (counted: 96.8 in the current build, where the function is in no unit; was 90.3 there). The size test is written `< 1`: `this` and the unit index tie on their key (-61) and the compare against the index's 0 decides it the wrong way; without it they are -57 / -59 and get the original's edi / ebp; left: the test is cmp 1 / jl where the original compares the index's 0 (cmp bp / jle), and the original stores noneCommanded = TRUE (1 in ebx) before the size test, ours after it in the loop preheader; `<= 0` has the original's compare (kind 0.9919, delta 0) but this and the index swap edi/ebp (0.9024); the tie does not move with the TU symbol count (shift_sweep: no shift varies) and the auto search toward this=edi,index=ebp only returns `< 1`

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/commandUnitsToLocation.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/commandUnitsToLocation.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/commandUnitsToLocation.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
