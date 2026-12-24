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

## The missing rotation step located (2026-12-24, 98.7, source unchanged)

Built for real, the `subX` arms variant (`ubp/w_C_subX.cpp`) scores 95.3 (the unit listing was right): the four
pairs are the original's, the wall arm's height index takes eax where the original takes edx.

`regassign_probe.py` on that variant (`ubp/ra_arms.txt`): the temporary of the probe row (line 221) is taken by
rotation in edx and leaves the pointer at eax. The temporaries of the two probe index arms take eax through a
preset preference (the division operands) and do not move the pointer; the logic value is a colouring
candidate, not a temporary. So at the wall arm the pointer is still at eax and the height index takes eax.
The original takes edx there (ecx is busy with the probe tile), so its pointer stands at ecx or edx: one
temporary between the probe row and the wall arm takes its register by rotation in the original where ours
has a preset preference or a candidate.

No effect on that (unit compile, 559 instructions each): the logic value as a named local (uint, int, const
or not, for both tests or only the wall test); all 48 combinations of statement order and sum order in the
zoomed-out probe arm.

Also without effect on the wall arm (2026-12-24): the probe loop's induction variables written out (the
doubled y, the screen y, or both, initialised in front of the loop and stepped in the `for` header, 30
variants; 559 or 568 instructions).

## Symbol numbers have no effect here (2026-12-24)

0 to 40 dead zero-initialised locals at the top of the function, compiled with the build's command line
(`ubpx/exact3.py`): the code of this function is byte-identical at every count (and renderMap /
renderGmOverlayBuilding in the same unit are undisturbed). The remaining rotation step is not an operand or
reload order decided by front-end symbol numbers.
