# spawnCrowFromNearbyTree (0x004F3150)

- Score: **98.3%**
- Source: `src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp`

## Status line

Register allocation of two loads

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
