# updateBuildingPreviewPosition (0x004E8430)

- Score: **98.1%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/updateBuildingPreviewPosition.cpp`

## Status line

one step in the scratch register rotation: the original loads the micro offsets into edx and eax, sets the three -1 locals through ecx and doubles the probe row in edx, ours use ecx and edx, eax and ecx; all else matches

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
