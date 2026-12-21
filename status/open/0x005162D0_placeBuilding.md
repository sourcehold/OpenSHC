# placeBuilding (0x005162D0)

- Score: **97.3%**
- Source: `src/OpenSHC/Map/TileMapState/placeBuilding.cpp`

## Status line

Style pass, asm differs; lowest is declared before highest: their two initial stores tie in the scheduler, which then keeps the IL order, the original's (sched_probe.py); the slot of that store and the position of one zero store before the first test are left

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/placeBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/placeBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/placeBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
