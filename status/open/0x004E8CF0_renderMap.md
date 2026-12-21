# renderMap (0x004E8CF0)

- Score: **53.0%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp`
- Best raw score kept in `status/best-raw/0x004E8CF0_renderMap.cpp` (see its header and README.md there)

## Status line

kind 0.900/delta 53: entity overlay offsets and GM ID read as (short) at the popup render, building mouse-ray magenta test as != with the building ID stored first, tile and offsets read before the orientation chain, wall-cost number drawn with one renderNumberWithShadow per game-mode arm (MSVC hoists the common pushes), siege status overlays read cursorOverlayAnimationFrame into a local before the unit-type switch, entity loop batches after the switch on a render flag (the late tail merge keeps the batch copy of the latch, which then moves up), LT25 loop as a do/while with a continue, rock lookups as rocks[organism - 2000], compare constants as the original spells them (>= 16/511/127/255/10/80/51, <= 2400/160/0, >= 0), health bar drawn with one renderGM per arm (MSVC merges the calls), rotated linkage value tested >= 256, BuildingRenderSomeTypeArray tested >= 0, tree/rock and gate-height arms and the first magenta test in the original order; remaining: the original keeps mapOrientation in esi across the column body and merges the three rotateByteLeft calls, a zero held in edi for the whole function, the dairy/hunter 1/0 flag; the other three magenta tests and the refreshRelatedOne / local_2c arms stay as they are (flipping them grows delta); the COL_MAGENTA tests keep the (ushort) cast (a magenta with bit 15 set would otherwise never match) (counted: 52.8 since the marsh-frame arm first, structurally closer: kind 0.900 -> 0.903, delta 53 -> 53; the 53.0% source is kept in status/best-raw)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
