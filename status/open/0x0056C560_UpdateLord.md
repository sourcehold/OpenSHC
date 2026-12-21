# UpdateLord (0x0056C560)

- Score: **79.6%**
- Source: `src/OpenSHC/Map/Units/UpdateLord.cpp`

## Status line

tick count read into a local first and the second game-mode test read volatile (the original compares it in memory twice and loads the tick count first); left: register allocation (the original keeps owner in edx and building in ebx at the top), 0 and 1 held in ebp/edi in the wall-attack arm, the two hurt-SFX calls share one tail, loot-loop base/index order

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateLord.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateLord.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateLord.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
