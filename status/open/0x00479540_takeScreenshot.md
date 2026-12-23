# takeScreenshot (0x00479540)

- Score: **99.3%**
- Source: `src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp`

## Status line

Reimplemented, every instruction as in the original; only two address names differ: the unnamed exception handler and a static of the library's basic_filebuf (_Stinit)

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
