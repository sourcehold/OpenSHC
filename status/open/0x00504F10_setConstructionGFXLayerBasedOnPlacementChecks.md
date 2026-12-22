# setConstructionGFXLayerBasedOnPlacementChecks (0x00504F10)

- Score: **87.4%**
- Source: `src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp`
- Best raw score kept in `status/best-raw/0x00504F10_setConstructionGFXLayerBasedOnPlacementChecks.cpp` (see its header and README.md there)

## Status line

87.4 with OPENSHC_FUNCTION_VISIBILITY_UNITS on, asm differs (65.7% without in a narrow build, where main reads 52.7 because that build's LTCG merges the repeated convertCommandBuildingTypeToBuildingType calls): the common loop keeps tile in ebx and spills rotation where the original does the reverse, and the keep sections' second outbuilding adds x where the original reloads originX, so the locals sit as i, originY, originX instead of originX, i, originY (counted: 72.7 since the first outbuilding offset is added to x and y in place in the two keep arms, structurally closer: kind 0.9874 -> 0.9893, delta 5 -> 0, 1303 instructions as the original; x then takes ebx where the original has ebp, a function-wide ebx / ebp swap; the 87.4% source is kept in status/best-raw)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   591 je       ->   603 mov eax, dword ptr [esi + G]       ours   593 ->   605 mov edx, dword ptr [esi + G]       src 325
target  orig   892 je       ->   894 add ebp, dword ptr [G]             ours   893 ->   895 mov edx, dword ptr [G]             src 604
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: counted 72.7, status stays 87.4; delta 5 -> 0, kind 0.9874 -> 0.9893, 1303 instructions as the original)

In the two keep arms of the main part the first outbuilding offset is applied to `x` (and `y`) itself, not to a
new `outbuildingX` local: the original does `add ebp, [off.x]; add edi, [off.y]` in place and reloads originX /
originY from their stack homes for the second outbuilding. That was the three extra instructions.

The cost: the in-place updates add references to the whole-function `x` candidate (key 220 -> 288). Before, the
order was this (esi), y (edi), the fail section's `tile` (240, ebx), then x (ebp); at 288 x is served before
those tiles and takes ebx. Everything that had ebx has ebp and the reverse, prologue push order included. The
original has the same in-place code with x in ebp, so its order is tile above x. The 87.4% source is
`status/best-raw/0x00504F10_setConstructionGFXLayerBasedOnPlacementChecks.cpp`.

## Still open (after this pass)

1. The ebx / ebp swap: a form that puts the fail section's tile above x (three identical arms triple x's
   reference as well: tile about 300, x about 316).
2. The common loop (source lines 284-336): the original computes `tile` into a stack slot and loads
   `uiBuildingRotation` into ebx in the block after `getBuildingSizeIndexMappingData`, and builds the result
   with `imul ebx, eax; imul ebx, eax; add bx, ...`. Tile computed after the call and rotation read after it:
   delta 98 (`skipPlacementFailChecks`, key 202 and ebx only, takes ebx for the whole function). The original
   needs rotation above skip at first-round time; skip gets +44 from every loop body because its test shares a
   block with the tile computation.
3. Operand order rows (barracks 511 / 534, tower loops 367 / 400, 391, gate house 411, hops farm 458, keep 627):
   they flip with spelling changes elsewhere and cannot be used to judge a variant.

Seen: `x = originX + k` where originX is a copy of a still-unmodified x joins the long x candidate as an
in-place update; a dead address-taking does not keep a variable as `cmp mem, 0` everywhere (its pieces are
loaded into a free callee-saved register later); the packer puts locals into dead parameter slots on both
sides here, so a parameter-slot offset in the original is not evidence that the source reused the parameter.
