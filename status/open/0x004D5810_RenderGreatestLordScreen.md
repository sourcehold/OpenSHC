# RenderGreatestLordScreen (0x004D5810)

- Score: **99.9%**
- Source: `src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp`

## Status line

The group text calls go through an inline helper (its parameters are coloured as named values, as in the original); the icon offsets are written at each use; left: in the first loop's preheader the matrix row pointer is loaded after the eight zero stores (original: before them)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
