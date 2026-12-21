# UpdateSiegeTower (0x00544750)

- Score: **85.2%**
- Source: `src/OpenSHC/Map/Units/UpdateSiegeTower.cpp`

## Status line

register allocation differs: the original keeps the owner in ebp and reloads the slot ID from memory; ours keeps the slot ID in ebp

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateSiegeTower.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateSiegeTower.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateSiegeTower.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
