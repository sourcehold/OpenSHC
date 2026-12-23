# findNearestEnemyAndHeadTowardsIt (0x0054A7B0)

- Score: **99.7%**
- Source: `src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp`

## Status line

Asm differs: the address of the unit's chasedEnemyUnitID in the last stance block is computed into eax, the original reuses esi (lea and store, two instructions)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
