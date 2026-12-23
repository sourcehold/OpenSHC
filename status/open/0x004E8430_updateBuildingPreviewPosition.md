# updateBuildingPreviewPosition (0x004E8430)

- Score: **85.9%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/updateBuildingPreviewPosition.cpp`

## Status line

kind 0.955/delta 9 (sub-tile index as subX * 2 + subY * 16 like the original; windowY read once into a local in the zoomed-out probe arm); round-3 search (140 permutations, best quick_diff 0.8107): the original spills windowY/windowX to the stack and keeps mouseY in ebp, and holds a zero in ecx across the minimap branch; register allocation; two vanishing tests on the mouse X around the hovered gate reset (85.9)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/updateBuildingPreviewPosition.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/updateBuildingPreviewPosition.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/updateBuildingPreviewPosition.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
