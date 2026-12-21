# computeAIZoneLayer (0x004A4470)

- Score: **88.8%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp`

## Status line

first pass: PathConnectionLayer test is cmp word mem,0 (original movsx+test), so direction takes ecx instead of edx

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
