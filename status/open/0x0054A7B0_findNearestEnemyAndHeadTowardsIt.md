# findNearestEnemyAndHeadTowardsIt (0x0054A7B0)

- Score: **98.6%**
- Source: `src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp`

## Status line

Asm differs: _playerID is read through DAT_UnitsState so the unit offset comes first in every [offset + this] address as in the original, but that read is now global-addressed and placed before this is copied; left: the original reads it through this after the x position, and the last stance-block store goes through eax instead of esi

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
