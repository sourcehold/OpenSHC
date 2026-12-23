# acquireShootTarget (0x0054B0D0)

- Score: **95.1%**
- Source: `src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp`

## Status line

the sum of the target's two heights loads its operands the other way round at both places, the enemy's y in the target loop takes a second movsx, and a few scratch registers of that loop follow from it

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings



Added 2026-12-23 (automatic sweep): tests on `unitID` around the first `_entityType = ...` assignment: kinds
0.9730 -> 0.9838 and 159 -> 103 differing rows, but one test stays (delta 11 -> 12, 803 instructions against
797). Not taken; worth a second look with other test operands.
