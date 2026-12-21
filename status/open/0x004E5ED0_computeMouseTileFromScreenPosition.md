# computeMouseTileFromScreenPosition (0x004E5ED0)

- Score: **96.1%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/computeMouseTileFromScreenPosition.cpp`

## Status line

isZoomedOutUnk is read into a local at the top and re-read after the height call (the original carries it in ecx across the probe loop's back edge); remaining: the original re-reads the field before the loop where our top local is spilled to the stack (a second read is merged by CSE, and the alias/fresh-local forms that avoid the merge move the zero register from edx to edi), plus an eax/ecx swap in the neighbour-direction index (local, operand-order and row-local forms compile identically)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/computeMouseTileFromScreenPosition.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/computeMouseTileFromScreenPosition.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/computeMouseTileFromScreenPosition.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
