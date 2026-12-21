# drawMinimap (0x004B66C0)

- Score: **99.9%**
- Source: `src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp`

## Status line

Two reloads at the first unit loop's back edge are swapped (a tie that moves with the declaration count)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
