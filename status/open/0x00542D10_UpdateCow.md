# UpdateCow (0x00542D10)

- Score: **58.8%**
- Source: `src/OpenSHC/Map/Units/UpdateCow.cpp`

## Status line

worker-state test written as an if chain (/GL kind 0.9475 -> 0.9503, delta 18 -> 14; raw 58.0 -> 54.5); register allocation differs: the original keeps the slot ID in ebp, zero in ebx then edx, and -1 in ebx; ours keeps zero in ebx throughout and -1 in ebp; two vanishing tests on the building around one unit store (58.8)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateCow.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateCow.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateCow.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
