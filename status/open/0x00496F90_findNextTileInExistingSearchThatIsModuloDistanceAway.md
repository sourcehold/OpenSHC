# findNextTileInExistingSearchThatIsModuloDistanceAway (0x00496F90)

- Score: **96.8%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/findNextTileInExistingSearchThatIsModuloDistanceAway.cpp`

## Status line

index and distance are in the original's registers (three identical arms around the result store); left: the generation read at entry takes edx where the original reuses eax, one scratch rotation step

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findNextTileInExistingSearchThatIsModuloDistanceAway.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findNextTileInExistingSearchThatIsModuloDistanceAway.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findNextTileInExistingSearchThatIsModuloDistanceAway.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
