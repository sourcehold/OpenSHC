# updateBuildingPreviewPosition (0x004E8430)

- Score: **98.7%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/updateBuildingPreviewPosition.cpp`

## Status line

one step in the scratch register rotation: the original loads the micro offsets into edx and eax, reads the ruin's type through ecx and doubles the probe row in edx, ours use ecx and edx, eax and ecx; all else matches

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

## Rotation: two places, one solved in scratch (2026-12-23, 98.7, source unchanged; scratch folder `ubp`)

`regassign_probe.py` (the pointer column is right, the register column is not always): at the first micro
offset load the pointer is at eax (busy: the index), ours takes ecx, the original edx. Three vanishing arms on
`subX` around `this->setupMouseTileXYFromFlatTile();` keep subX (ecx) alive past that load: the load takes
edx and the four pairs of the status text are the original's (variant `w_C_subX.cpp`).

That form is not committed: the pointer is then at eax behind the `lea edx` of the probe row, and in the wall
arm of the loop the height index (`movzx edx, byte [ecx + HeightLayer]` in the original) takes eax in ours.
Both arms then start with the same three instructions and are merged at the head (559 instructions against
562). In the original that load skips eax (ecx is busy with the probe tile), so either the logic value is
still live there or one more temporary took eax by rotation between the `lea` and the wall arm.

Measured on top of that variant, all without effect on the wall arm (7 rows, 559 instructions):

- three arms on 18 variables around 16 statements of the loop;
- a named local for the logic value (arms on it wreck the global allocation, 136 rows);
- 12 forms of the wall arm's height test (locals for the offset, the height or the result, casts, pointer
  forms, the comparison turned round);
- 35 rewrites of the two probe index arms (with and without locals, const, a local for viewportY / windowY);
- the probe quadrant as a switch, const, unsigned or assigned after its declaration;
- 14 forms of the micro offset index (doubled local, row local, member reads, a pointer to the pair).

Needed: one temporary by rotation between line 220 and the wall arm that leaves no instruction, or the logic
value live in the wall arm without making it a heavier candidate.
