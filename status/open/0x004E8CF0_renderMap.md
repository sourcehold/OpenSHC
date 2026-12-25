# renderMap (0x004E8CF0)

- Score: **91.1%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp`

## Status line

this in ebx and the tile index in ebp through the column loop, the edge part, the second-pass building section (one shared colour test, overlay pushes hoisted) and the tail and third loop registers are the original's: the second-pass floater id keeps edi from the column top through identical arms around the three floater draw calls (kind 0.9906, delta 7, 3768 of 3771 instructions); open: the second-pass floater part keeps the y offset in ecx / memory against esi and hoists only one draw position, pixelColour's stack slot lies ahead of three others, the tile index register at both column tops, register swaps in the unit and entity loops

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

## Map orientation at the top of the column loop (2026-12-24, 80.0 -> 80.1; delta 32 -> 28, kind 0.9775 -> 0.9780)

The original loads `mapOrientation` into esi at the top of every column iteration (`mov esi, [G]` between the
`this` load and the tile `lea`) and uses esi in the rotate block. A plain `int const orientation = ...` at the
top sinks to its first use (same code as before). Assigned in three identical arms on `rowStartTileUnk` in
front of the tile index, the load stays at the top in esi. Two arms: no effect; arms on `columnUnk` or
`rowWidth`: the load is there too but the unit ratio is lower.

Left at that place: `this` is loaded into eax for the tile read and into ebp later, where the original loads
it into ebx at the top and keeps the tile in ebp. Arms on five test variables around the tile index, the logic
read and the logic store (scratch `rm2/as1`): all worse (unit ratio 0.83 against 0.86).

## Sea arm: rows left stored next to the y offset (2026-12-24, structural: delta 28 -> 27, counted 78.8)

The original stores `DAT_RenderMap_RowsLeft = 8` right behind `DAT_RenderMap_YOffset = 0`, in front of the
plateau test, not at the end of the sea arm. Moved there: kind 0.9792, delta 27, 3774 instructions (3771),
unit ratio 0.8602 -> 0.8612, but 78.8 in the build. The earlier source is in `status/best-raw`.

Still there: ours pushes the 2 of `notifyAmbientSoundEvent(2)` in each of the seven sea arms (`push 2; jmp`),
the original has one `push 2; mov ecx; call` behind the join (push 465 against 454).

## Sea arm: its own ambient sound call (2026-12-24, structural: delta 27 -> 16, 3771 instructions, counted 79.1)

The seven `push 2; jmp` came from a tail merge: ours merged the sea arm's `notifyAmbientSoundEvent(2)` tail
with the river arm's `notifyAmbientSoundEvent(7)` tail (`mov ecx; call; mov ecx, [G]; mov edi, [G]; jmp`),
which leaves only the push in the sea arm, and the jumps into it are threaded so every sea sub-arm pushes.
The original's sea tail is not identical to the river's: it has `xor esi, esi` behind the reloads (the zero of
the code behind the chain lives in esi there and is set up in each arm).

With the sea call under another name (`MatchAlias::renderMap::SFXState`, `/alternatename` to the real
function) the tails stay apart: push 458 (454), call 108 (108), 3771 instructions, kind 0.9806, delta 16, raw
79.1. One row short of the original there: the `xor esi, esi`.

Left behind the chain (source lines 541-553): the original keeps a zero in esi from each terrain arm through
`cmp [flatView], esi`, `cmp [this+0xbc], esi` and the two zero stores; ours uses immediates and a late
`xor eax, eax`. Three arms on each of the five zero stores there (test variables `tileBuildingID`,
`layerTileIndex`, `columnUnk`; scratch `rm2/as2`): no structural gain.

### Tried on the 79.1 form, no gain (2026-12-24, scratch `rm2`)

- `this` used in the border arm through vanishing arms (so its piece would start at the column top, where the
  original loads it into ebx): 18 variants (`as3`, `as4`), all more differing rows (687+ against 656).
- Second-pass building overlay (lines 2158-2187): the original loads the misc display value into eax and
  keeps the masked copy in ecx, so both call arms start with the same pushes and c2 hoists them in front of the
  branch (`push; push; push; mov ecx, ebx; push esi; je; call A; jmp; call B`). Ours has the two registers
  exchanged, the arms differ in one register and nothing is hoisted (4 pushes too many, and a second copy of
  the colour test). A named value (ushort, uint, int, short) or a named masked value: same code.
- `floaterYOffset += getBuildingHeightForBuildingID(...)` for the original's `add ebp, eax` at line 794: 18
  instructions lost elsewhere (3753), not kept.
- Note for sweeps: `armsweep.sh` compares with `--sbs -s`, whose ratio is on another scale (this form:
  0.8388, 656 rows); compare its output with that baseline, not with the plain ratio 0.8626.

### Register costs of `this` and the tile index (2026-12-24; `reg_scores.py --whycost layerTileIndex`, scratch `rm2/why.txt`)

When the column loop's piece of `layerTileIndex` is served, ebx is its only legal register (ebp is not legal:
candidates served earlier hold ebp inside its range, among them `positionY`, `floaterYOffset`, `overlayX`,
`iconX`, `cursorX` and the pieces of `DAT_GmImageAddressToBeRendered` and `DAT_RenderMap_DrawSomeY`). It takes
ebx although `this` pins ebx with 26400 there; `this` is served afterwards and is left with ebp, pinned by
`whiteCapImage` (10400) and `innerColumn` (1600). In the original the tile has ebp from the column top to the
end of the unit loop and is a reloaded scratch value in the floater part (where ebp is the floater y offset),
so its piece ends earlier there. The lever to look for: what cuts the tile's piece in front of the floater
part, so that ebp is legal for it and ebx stays free for `this`.

## Symbol numbers: positionY declared at the top (2026-12-24)

c2 orders sum operands, and three groups of reloads behind loops, by a hash of front-end symbol numbers (see
the renderGmOverlayBuilding note). Scan with 0..65 dead zero-initialised locals at the top (`rmpad/`, compiled
with the build's command line through `rmpad/exact2.py`): 5, 6, 9 or 10 give all three reload groups in the
original's order (`ebp esi | ebx ecx esi ebp | esi edi ebp`) but turn the unit's drawY sum to
`global, bp, [esp+0x64]`; the original has `global, [esp+0x64], bp`. `short positionY = 0;` declared at the
top instead of `short const positionY = ...` at its assignment gives positionY the lowest number: all three
the drawY sum is the original's at every pad count. The third reload group still needs 4, 5, 8 or 9 dead
locals behind it (0..3: `ebp edi esi`, 6, 7: `esi ebp edi`); five are in the source. Build: 79.1 unchanged at one decimal,
slightly better beyond it. `rmpad/sites2.py` and `rmpad/adds.py` print the four places from the object code.

## `this` in ebx, tile index in ebp, overlay pushes hoisted (2026-12-24, 79.1 -> 84.8; scratch `ag_rm3`)

Unit numbers: ratio 0.8637 -> 0.9026, kind 0.9809 -> 0.9865, delta 16 -> 18, 3785 instructions against 3771
(was exactly 3771), `--sbs -s` differing rows 705 -> 498. Exact compile 15680 bytes `c5a25315`;
renderGmOverlayBuilding (`5dfd7a7d`) and updateBuildingPreviewPosition (`25742aea`) unchanged. The earlier
best-raw file (80.1) is superseded and removed.

1. **`this` ebx / tile index ebp through the column loop.** After the re-split rounds both have a piece over
   lines 313..930 (256 blocks) with ebx as the only legal register; the tile's key was -1348 against -2084 for
   `this`. The two mouse-ray stores (`mouseRayBuildingID = tileBuildingID; mouseRayUnitID = 0;`) in three
   identical arms on `columnUnk` give `this` two more blocks with uses (key -1460): it is served first, takes
   ebx, and the tile is cut and gets ebp. The reload of `this` at the column top and the homes (0x34, 0x10)
   match too. One store in arms does nothing; the pair is needed.
2. **`floaterYOffset += getBuildingHeightForBuildingID(...)`** (the original's `add ebp, eax`). Alone it drops
   the offset's key from 732 to 620 and it takes ebx; three arms on `floaterID` around
   `floaterYOffset = DAT_RenderMap_YOffset + 20` put it back in front (ebp).
3. **Second-pass overlay calls without locals**: arguments written in both calls; the pushes are hoisted in
   front of the branch as in the original (`push eax; push ecx; push edx; mov ecx, ebx; push esi; je`). Only
   together with 4.
4. Three arms on `pixelColour` around the first-site `mouseRayUnitID = 0` in the second pass (found by sweep;
   mechanism not traced; without it 556 rows).
5. unitID slot: three arms on `rowStartTileUnk` around `unitID = units[unitID].nextUnitOnTheSameTile`
   (weight 14 -> 16, slot right behind the tile index as in the original).
6. rowStartTileUnk slot: three arms on `rowStartTileUnk` around the first `wallDrawnUnk = TRUE` (weight 8 -> 9).

Not built: `ag_rm3/F2.cpp`, the same with the old orientation arms replaced by a plain `int const orientation`
(unit numbers equal, 499 rows, exact hash `b724ba96`).

Still open:

- edge part (lines 753-792, about 70 rows, +6 instructions): the original cuts the tile's ebp piece at line
  748, loads `DAT_RenderMap_DrawSomeY` into ebp and reloads the tile into esi; ours keeps the tile in ebp to 801
  and reads DrawSomeY from memory (its piece is served before the tile's but has no legal register);
- second pass: floaterID2 on the stack (original edi, pixelColour in memory); a second copy of the colour
  test (+6), the original shares one;
- zero register from the arms of item 1: `xor edx, edx; cmp edi, edx` for `test edi, edi`, `cmp [G], edx`;
- tail and third loop (about 100 rows): ebp and edi exchanged; right in the allocation where the floater
  offset takes ebx (`a1.cpp`);
- slots (70 rows): tileBuildingID needs weight 15 (has 13); pixelColour between innerColumn and
  rowStartTileUnk; the third loop's tile pointer in front of row / boundUnk;
- unit loop and entity loop register swaps.

No gain (rows; this form 498): `+=` alone 776; dead address-taking of pixelColour 691; arms on only one
mouse-ray store 749 / 762; 21 other test variables for item 1 601-675; edge draw y as a local (folded), with a
barrier 1064, as a three-arm local 606-648; named misc value 605-612; one overlay local kept 521-523; first
colour-test site in the original's store order 545-586; arms to raise floaterID2 598-691; arms on
`tileBuildingID = BuildingLayer[...]` 474 but the tests stay in the code; about 1790 single-place arm variants.

## Edge part solved: the mouse-ray arms were the problem (2026-12-24, 84.8 -> 88.7; scratch `ag_rm4`)

Ratio 0.9026 -> 0.9181, kind 0.9902, delta 18 -> 10, 3779 of 3771 instructions, differing rows 498 -> 402
(38 slot-only). Exact 15664 bytes `e3a90b41`; the two neighbours unchanged. Best raw 88.9 (delta 12, 3781,
`0a110bf8`) is in `status/best-raw`: the edge fix only.

Edge part (69 differing rows -> 3): DrawSomeY in ebp from the join block on, the tile reloaded into esi, the
first arm shares its tail, `test edi, edi` without a zero register, tileBuildingID in slot 0x20.

Cause: `DAT_RenderMap_DrawSomeY` is not live in the `*ptrColor != MAGENTA` test block (the stores behind it
may alias it), so in an early re-split round the store block opens a region of its own. The join block behind
the `if` lists its predecessors as: last block of the then-arm, the `tileBuildingID != 0` test, the else
block, and joins the first that has a region. With one store block that is the store block and DrawSomeY gets
a piece starting there. With the three arms from the previous pass an edge block from the `tileBuildingID`
test came first, the join stayed in the big region and DrawSomeY kept one long piece without a register.

Fix: the mouse-ray stores are plain again; the arms that put `this` in ebx sit at the pair
`pixelColour = *ptrColor; *ptrColor = MAGENTA` (four arms: three leave `this` behind the tile index, 755 rows;
five or more 451-704). Serve order on the final form: `this` (ebx), DrawSomeY's edge piece (key 180, ebp),
then the tile, which is cut in front of the store block (edge piece esi, floater piece ecx).

Also: `floaterYOffset2 += getBuildingHeightForBuildingID(...)` in the second pass (`add esi, eax`); the first
test variable of the colour chain is tileBuildingID (already in edi, no dead load); two test variables
swapped for slot weights (rowStartTileUnk at the unit chain, innerColumn at the second-pass first site).

Plain `int const orientation` is not equal on this form (loses `xor esi, esi; cmp [G], esi; jne; mov [G], esi`;
delta 13, 414 rows): the orientation arms stay.

Still open:

- second colour-test copy (+6): with a plain first site the first site is exact, but the second site's test
  is copied into its three call predecessors with `mov dx` against `mov cx`, does not merge, and the overlay
  pushes are no longer hoisted (3792). Needed: one more scratch step in front of the overlay call blocks;
- pixelColour takes edi in the second pass's building section, floaterID2 reloaded behind it; floaterYOffset2
  in ecx / memory (original esi, stored once at 0x70);
- tail and third loop (about 100 rows): zero in edi, cursorX in ebp;
- slots: innerColumn / pixelColour exchanged at 0x38 / 0x3c (both weight 10; pixelColour would drop to 9 with
  a shared colour test); `ag_rm4/w5.cpp` has the 0x44 / 0x48 pair right too but scored 88.8, norm 78.1;
- column top: scratch registers of the tile index sum (columnUnk edx, original eax), missing
  `mov esi, [esp+0x44]`.

No gain (rows; this form 402): exit shapes of the mouse-ray block with the arms kept (498-504); arms followed
by a repeated statement or `_WriteBarrier()` (696-740); whole if / else three times (500, 573); the colour
chain on 16 test variables with 3 to 5 arms; six forms of the second-pass first site (446+); arms around the
floaterYOffset2 assignments (405+); arms on floaterID2 in 21 places (best 392 but the test stays); tail: 60
single arm places, chains of 3 to 6 around the last zero stores, eight declaration orders (no register change).

## floaterID2 keeps edi: second colour test, tail and third loop (2026-12-25, 88.7 -> 91.1; scratch `ag_rm5`)

Ratio 0.9181 -> 0.9375, kind 0.9906, delta 10 -> 7, 3768 of 3771 instructions (was 3779), differing rows
402 -> 333 (35 slot-only). Exact 15652 bytes `0bea6eb6`; neighbours unchanged. Raw now beats the kept
best-raw (88.9), which is removed.

Source: the second-pass first colour site is plain again (`mouseRayBuildingID = buildingID2;
mouseRayUnitID = 0;`, no arms on `pixelColour`); in the second-pass floater loop each of the three draw calls
sits in identical arms tested on `floaterFlags2` (`renderGMWithAlphaMask` two arms, `renderGMWithBlending`
three, `renderGM` three). Tests and arms vanish. Other test variables or counts: 342-468 rows.

One cause for three open items: `floaterID2` is read at the column top and is live but unused across the
whole building section (key -324). The saved pixel colour's second-pass piece (key 32) was served first and
took edi; `floaterID2` was split and spilled.

- Building section (32 -> 12 rows): with more uses in loop blocks the floater ID is served first and keeps edi
  from the column top. The pixel colour stays in memory and its reload moves the scratch rotation one step:
  the drawbridge condition and both overlay call blocks get the original's registers, the second colour test
  uses `cx`, the two tests merge and the overlay pushes are hoisted.
- Third loop and tail (93 -> 21 rows): the ebp / edi exchange was a pin. The function-wide zero constant had
  edi as its only legal register and charged it +1800 (`reg_scores.py --whycost`: "PIN +1800 by (temp)"), so
  iconX, cursorX and the third loop's image avoided edi. With `floaterID2` in edi early the zero has no legal
  register and the pin is gone.
- Slots: `_zoomOffset` (0x44), the first-pass 0x48 slot and `tileBuildingID` are right.

Still open:

- second-pass floater part (about 58 rows, 3 instructions short): `floaterYOffset2` in ecx / memory (original
  esi, stored once at 0x70); the original hoists DrawSomeX into ebp and DrawSomeY into edx behind the height
  call, ours only DrawSomeY into ebp;
- slot order at 0x30-0x3c (about 29 slot-only rows): `pixelColour` has weight 12 and sits ahead of
  `_displayLayerLogicalValue`, `this` and `innerColumn` (all 10); the original has those three first;
  the second-pass misc pointer shares the old `floaterID2` slot (0x20, original 0x48);
- second-pass column top (22 rows): tile index in ecx (original eax, reloaded into esi);
- first-pass column top (17 rows), unit and entity loop register swaps.

The four older arm places (lines 306, 681, 723 and 842 / 1710) are all still needed (340-631 rows without).

No gain: `pixelColour` as a TruncatedInt union, one `floaterID` for both passes, named drawbridge x / y
(all identical); arms on `floaterID2` at 14 places (445-607); arms at the next-floater statement or flag read
(366-714, tests stay); the whole draw `if` in three arms (90.9 in a build but two compares left, delta 17);
one-trip loops; natural forms of the floater part (402-444); block-scoped pixel colour with a dead
address-taking (415); one shared colour test through `goto` (533); a temporary for the first-pass colour
read (633).
