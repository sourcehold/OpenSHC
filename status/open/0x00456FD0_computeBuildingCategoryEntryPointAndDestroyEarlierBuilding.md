# computeBuildingCategoryEntryPointAndDestroyEarlierBuilding (0x00456FD0)

- Score: **84.8%**
- Source: `src/OpenSHC/Game/GameStateStructures/computeBuildingCategoryEntryPointAndDestroyEarlierBuilding.cpp`

## Status line

this/entry ptr ebx-ebp swap

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Game/GameStateStructures/computeBuildingCategoryEntryPointAndDestroyEarlierBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Game/GameStateStructures/computeBuildingCategoryEntryPointAndDestroyEarlierBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Game/GameStateStructures/computeBuildingCategoryEntryPointAndDestroyEarlierBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
