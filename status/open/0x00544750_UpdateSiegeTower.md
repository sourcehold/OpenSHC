# UpdateSiegeTower (0x00544750)

- Score: **99.8%**
- Source: `src/OpenSHC/Map/Units/UpdateSiegeTower.cpp`

## Status line

the two loads of the engineer's x sum (position offset, tower x) take edx and ecx where the original has ecx and edx; every other instruction is identical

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
