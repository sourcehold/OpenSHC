# renderMap (0x004E8CF0)

- Score: **55.9%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp`

## Status line

kind 0.921/delta 44: entity overlay offsets and GM ID read as (short) at the popup render, building mouse-ray magenta test as != with the building ID stored first, tile and offsets read before the orientation chain, wall-cost number drawn with one renderNumberWithShadow per game-mode arm (MSVC hoists the common pushes), siege status overlays read cursorOverlayAnimationFrame into a local before the unit-type switch, entity loop batches after the switch on a render flag (the late tail merge keeps the batch copy of the latch, which then moves up), LT25 loop as a do/while with a continue, rock lookups as rocks[organism - 2000], compare constants as the original spells them (>= 16/511/127/255/10/80/51, <= 2400/160/0, >= 0), health bar drawn with one renderGM per arm (MSVC merges the calls), rotated linkage value tested >= 256, BuildingRenderSomeTypeArray tested >= 0, tree/rock and gate-height arms and the first magenta test in the original order; remaining: the original keeps mapOrientation in esi across the column body and merges the three rotateByteLeft calls, a zero held in edi for the whole function, the dairy/hunter 1/0 flag; the other three magenta tests and the refreshRelatedOne / local_2c arms stay as they are (flipping them grows delta); the COL_MAGENTA tests keep the (ushort) cast (a magenta with bit 15 set would otherwise never match); the header is exact up to the row loop (height range call in each zoom arm, the dead menu view load, in-place orientation offsets), one rotateByteLeft call reached from the three orientation arms, the organism pointer with a memory home, the cursor overlay as one switch; the marsh frame resets at >= 511 as in the original; vanishing tests found by the sweep (55.9)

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

## Agent pass (2026-12-22: 52.8 -> 55.9; kind 0.9031 -> 0.9207, delta 53 -> 44, calls 110 -> 108 = the original's; 32 bytes long)

In (each one confirmed in the side-by-side listing):

- Header, now exact up to the row loop: `setMapSurfaceHeightRange` called in each arm of the zoom test; the
  original's dead load at 0x4E8F67 (`currentMenuViewType`, replaced by `activeMenuTab` for 14 or 12, result
  unused) as a local tested by `if (menuView == 0) {A} else {A}` (the arms merge, the test goes, the loads stay);
  orientation offsets as in-place swaps and negations; `ptrColor` assigned then `+=` twice; the clear loops
  indexed over `units[i]` / `buildings[i]`.
- Row loop `for (row = renderPass; row < boundUnk; row++)` with the border test as a `break`; row width assigned
  in both arms; `columnUnk = _zoomOffset` as the `for` initialiser in both passes.
- One `rotateByteLeft` call reached by `goto` from the three orientation arms.
- `short* const organism = &OrganismLayer[layerTileIndex]` with a dead address-taking (the original stores the
  address once and reloads it).
- `(miscDisplay & 0x80) != 0` and `(DAT_00ed3148 & L_ROCKY) != 0` for `(char)x < 0` (`jns`); marsh frame reset at
  `>= 511` (the original is `cmp 0x1ff; jl`: the old form was off by one); image indices in locals first (no
  `setl`); `if ((char)(rng_1 & 1) > 0) break;` in each arm; `isMainTileUnk` set in a branch; the cursor overlay
  as one `switch` over 1-5, 1000, 1001.

## Still open (after this pass)

1. The zero: the original re-zeroes esi locally after calls and stores it to globals; ours uses immediates or
   one long-lived zero (xor 40 / 35).
2. `&GfxLayer[layerTileIndex]` is kept in a slot and in esi through the river arms; the original addresses
   `[ebp*2+G]` each time. Because of it ours hoists `push 2` into seven sea arms where the original has one
   shared `push 2; mov ecx; call`.
3. `mapOrientation` loaded into esi at the top of every column iteration in the original.
4. `_displayLayerLogicalValue` kept in eax across the rotate block; the constant pushed per arm there.
5. Unit `drawY` / `drawHeight1` (0x4EA340-0x4EA402): the original keeps `(short)(char)negativeHeight` in a word
   slot and `spriteOriginY` zero-extended in a dword slot and computes in 32 bits; the types need working out.
6. The `renderBatchMode == 1` arm has its own `scheduleUnitForBatchedRendering` call in the original; the unit
   loop's latch jumps back to the head test (ours copies it, four instructions); the second pass keeps the tile
   in a slot.

Tried, not kept: three `rotateByteLeft` calls with a named result; a ternary argument (branchless `sete; lea`);
the unit loop as `do { } while` (delta 71); a `short` local in the drawY arithmetic (delta 72).

In this function one early edit shifts the allocation everywhere (the height range call in both arms alone took
the long-lived zero out of edi and removed 14 `mov`): judge local fixes in the side-by-side listing, not by
delta alone.
