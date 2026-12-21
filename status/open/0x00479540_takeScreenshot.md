# takeScreenshot (0x00479540)

- Score: **94.8%**
- Source: `src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp`

## Status line

Calls into the compiler's own std::ofstream that reccmp cannot map; register allocation differs

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
