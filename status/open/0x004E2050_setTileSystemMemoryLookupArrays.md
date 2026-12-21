# setTileSystemMemoryLookupArrays (0x004E2050)

- Score: **72.7%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp`

## Status line

kind 0.913/delta 3: orientation 6 inner2 counter merged into x by us (original keeps its own spilled counter, trip count still 201), orientation 4 exit values of column/rowBase not folded (original tail uses y=0 and lea -1, add -1), reg alloc (this in ebp, orientation 6 first loop registers renamed)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
