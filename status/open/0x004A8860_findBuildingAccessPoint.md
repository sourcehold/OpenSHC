# findBuildingAccessPoint (0x004A8860)

- Score: **79.7%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp`

## Status line

building pointer adds base (add r,G), registers rotated (building/yOffset/height); vanishing tests found by the sweep (79.7)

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
