# renderMap (0x004E8CF0)

- Score: **99.1%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp`

## Status line

one local per value, layers and fields read directly, one innerColumn and one column counter for all passes, the row start in one variable; a test on unitID with two identical arms around the fire, disease and blast height choice gives the first entity loop the original's registers and the view height and unit ID their slots, a barrier in front of the tree picture makes the tree part read the ground offset from memory, and the two ballistas are separate equal cases (the original's constants); the height store of the flat view in both editor arms (merged behind the editor test, so the zero keeps esi as in the original); two tests with identical arms at the sea constants read the tile offset early, so the three pictures subtract the ground offset first as in the original; left: register/order differences in the tree call arguments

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

## Open

3,790 of 3,792 instructions are there, and all eight jump tables lead to the original's arms. What differs is
registers, stack slots, the order of a few sums and one load in front of the first entity loop (`tileLogic`, below):

1. **First entity loop.** The original has `DAT_RenderMap_YOffset` in ebp and reloads the tile from its slot; ours has
   the tile in ebp. In the compiler's colouring the tile is served before the y offset is split into small pieces.
   The original's split needs one value (the crow step) to empty the candidate lists of the zoom flag, the sync
   status and the y offset at once. In ours the flat view flag is served in front of the crow step and the three
   are emptied one after the other. With the crow step forced to the front in the debugger the loop is right, but
   the tile leaves ebp in the second entity loop and in the picture part behind it.
2. The zero of `_flatView` in front of the flat pictures is in eax instead of esi.
3. The view height and the unit ID have each other's stack slot.
4. Four sums subtract the two offsets in the other order.

## Tried without gain

- 88 shapes of the two entity loops (for, while, do, breaks and continues).
- The statement orders of the ballista cases, nine shapes of the flat wall arm.
- Two separate, equal cases for the two ballistas give the original's two constants there and 0.1 points. Left out:
  nothing else speaks for two cases.

## Before an edit

- The reading hangs on the number of locals in the whole function, because the compiler orders sums and ties by a hash
  of the symbol number. This text reads the same with up to 2 locals more, 0.4 points less with 3 to 10, about 13
  points less with 12 or more, and 14 points less with two fewer.
- `flatImages` (three blocks) is a local for that reason only and says nothing about the original.
- The second entity loop needs its `if` around the `do/while`. As a while loop the function loses 13 points.

## Two reads moved (2026-12-24, 95.8 -> 96.3)

Neither change alone brings anything, together they do:

- `tileLogic` in front of the first entity loop: the tile's logic value, for the two merlon tests of the heads. The loop calls
  five functions; neither they nor anything they call touches `LogicLayer`, and the tile stays the same. It costs one load that
  the original does not have there (the original reads the layer at the test), so it is probably not the original's form.
- `pillarImage` is gone: the river arm and the plain arm read `PillarGFXLayer` themselves, as the wall arm does. The picture part
  behind the entities has the original's registers with it.

Also written plainer, no effect on the reading: the assassin's state is compared twice instead of going through a local in the
condition.

### What the first entity loop needs

More on the first point of the list above, from the serve order in the debugger:

- The flat view flag (key -1040) takes ebx. That leaves only two values without a register, the sync status and the ground offset.
  c2 cuts all of them at the block borders ("joint cut") only when one serve empties at least three. With a third one the ground
  offset would get a piece for the loop alone, with only ebp left for it: the original's registers.
- Four more reads of `this` in the floater loop (a test with a volatile, not a proposal) also force the cut and put 34 rows right,
  but then the ground offset gets ebx and the flag ebp. So the third value is another one.
- Tried without gain: 45 forms of the two floater loops with the flags read from the field at every use, and the three birds or
  the two tower directions as arms of their own (the compiler does not join them).

### One reference to the unit ID is missing (2026-12-24, diagnosis, nothing in the source)

One extra read of one value per block (1304 single-file compiles, a store to a volatile that exists for the test only) shows
which value is short and where:

- One more read of `unitID` in the first entity loop puts right: the slots of the view height and the unit ID, the zero in esi in
  front of the flat pictures, the unit loop's rows and all but 2 of the first entity loop's 28. 61 differing rows instead of 75.
- A read of `unitID` between the floater loop and the unit loop puts only the slots right. A read of `INT_00ed3154` in the entity
  loop puts only that loop right.
- The original does not read the unit's slot (0x14) behind the unit loop. So the reference counted for the registers and left no
  code, as a test whose two arms are the same does.

With such a test (`if (unitID == 0) {A} else {A}`) around the height choice of the fire, disease and blast case the text reads
0.978 in the single-file estimate, where the committed text reads 0.964. It needs no `tileLogic` then, and without the pillar
change it goes from 0.846 to 0.974. This speaks for a test in the original, it does not prove one. It is not in the source: it does nothing.

With the test the second entity loop and the picture part have the tile in ecx, not in ebp (29 rows). A second read of `unitID`
in the second entity loop puts those right and the first loop wrong again.

Tried for a plain form that carries the reference, without gain:

- The step to the next unit written out where a hidden assassin is skipped, instead of the two gotos, or at the end of both arms
  (0.69 to 0.73, `this` loses its register).
- 360 spellings of the entity switch: the ground offset and the brazier's and heads' heights in three or four forms each. The best
  are the same code as now.
- One variable per role (offsets, steps, IDs, flag positions; 25 groups): no gain. Only `unitID` together with `groundYOffset`
  or `entityStep` reads higher (0.969). The original keeps them in slots 0x70 and 0x50 and the unit ID in 0x14, so they are not
  one variable.

## Added by later sweeps on the earlier form of this function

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

## unitID test, tree barrier, two ballista cases (2026-12-25, 96.3 -> 98.9, subagent, scratch folder `ag_rm10`)

Unit compile: delta 2 -> 1 (only xor 40/41 left), kind 0.9966 -> 0.9970, ratio 0.9735 -> 0.9765, `--sbs -s` rows 84 -> 44
(about 13 of them `-G` mask rows of the filter); 3772 instructions against 3771.

1. `tileLogic` removed; the two merlon tests read `LogicLayer` directly.
2. The unitID test of "One reference to the unit ID is missing" around the fire/disease/blast height choice: the first
   entity loop and the view height / unit ID slots right. Alone 3779 / delta 10: the ground offset stays in ebp into the
   tree part, where the original has the tile, and the pillar arms stop merging.
3. `_ReadWriteBarrier()` in front of the tree's sprite statement (swept over every statement between the second entity
   loop and the pillar part; the tree block is best): the tree part reads the ground offset from memory as the original;
   both entity loops and the pillar part right.
4. The two ballistas as two separate equal cases in both switches: the original's `mov ecx, 0x24; lea eax, [ecx-0x11]`.
   Swapping the offsetY / offsetX statements instead swaps eax/ecx in every other case (0.9665).

Left: the `xor eax, eax` for `_flatView`'s zero in front of the flat pictures (~537; the original reuses esi); four sums
with the offsets in the other order (source order does not change them: symbol-number hash); the scheduling of the tree's
renderUnitAnimation arguments; display-only rows (`[ebp*4-4+G]`, `0xbfff` / `-0x4001`). Ruled out for the zero: identical
arms on 8 variables around statements in 495-545, barriers there, other forms of the unitID test (`!=`, `<`, `>`, three
arms); ~150 other places for the unitID test (only the switch cases work); a second test on unitID, layerTileIndex,
entityID, organismID, tileBuildingID or entitiesDrawn in the second loop (~500 variants); a barrier on `&= L_SEA` (165 rows).

### The extra xor fixed (2026-12-25, 98.9 -> 99.0, subagent, scratch folder `ag_rm12`)

`DAT_RenderMap_YOffset = 8;` as the first statement of both editor arms instead of the first statement of the
`if (_flatView)` arm: merged back between the editor cmp and its je; 3771 instructions as the original, delta 0, kind
0.9973, ratio 0.9775, sd.py rows 42 -> 39; the flat block (535-544) matches. The cut was ColMakeSplitPoint returning to
10b16133 (region-border split in InsertAdditionalSplits) at the last tuple of block 185, for the edge from 185 to the
join at line 626 (region g30 via an edge block at IAS line 481, while 185 is in g8). Worse: tileBuildingID read in both
arms of `if (_flatView)` (also fixes the xor, but shifts the scratch rotation of 640/657/677; 0.9748); barriers in the
else arm (layout moves). real_shift_sweep `--before` 0-31: renderMap identical at every shift; the sums' symbol ids
are numbered per function, so unit padding cannot reorder them. Left: the four sums (701, 2148, 2383, tree call), the
tree call's argument registers / order, constant display rows.

## Findings on the earlier match/function-order source (before the merge of reimpl/progress-627)

#### Tried on the 79.1 form, no gain (2026-12-24, scratch `rm2`)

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

#### Register costs of `this` and the tile index (2026-12-24; `reg_scores.py --whycost layerTileIndex`, scratch `rm2/why.txt`)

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

### The extra xor: where the zero is cut (2026-12-25, diagnosis, scratch `ag_rm11`)

tuple_dump at update and color_probe --uses at stage 8: our zero's piece in esi covers blocks 181-185 (lines 527, 530,
535) and ends at the `_flatView` test; the flat block (186: YOffset = 8 and the editor test) and the editor then-arm
(187) get a piece of their own in eax (the extra xor); the else arm (188) gets edx as in the original. The original
keeps esi through 186-187, so there must be no cut between 185 and 186. At stage-8 round 8 the zero is still one piece
(275..535, 537-539, 541-544); by round 15 it is split into 322-535 (key -68), 537-539 (key -17631) and 541-544. The IAS
region trace shows no PEDGE/SEDGE split at the 185/186 edge in any round, so the cut comes from another splitter
(InitialSplitPoints, BlockSplits, or a ColMakeSplitPoint caller at 10b146c4 / 10c25368), not from region borders.
Next: stage 8 with OPENSHC_USES_NTH 9-14 to find the round, then trace the ColMakeSplitPoint caller at lines 535-537
(IAS lines are file line - 108). The sums and the tree call arguments were not reached.

### Three tile-offset sums flipped (2026-12-25, 99.0 -> 99.1, subagent, scratch folder `ag_rm13`)

The three sums share one compiler temporary for the tile offset (`imh[DAT_GmImageAddressToBeRendered].tileOffset`),
id 0x1d69. c2 numbers it while building its hash table: hash-phase start (0x1b00) plus the number of entries hashed
before the expression's first appearance (617); the first appearance anywhere in the function takes the slot. The
sums flip when the id falls at 0x00-0x75 within its block of 0x400. Two tests with identical arms around the sea
branch's `YOffset = 0` / `RowsLeft = 8` read the expression early (id 0x1c08); the arms merge after allocation, no code
is left. 3771 instructions, delta 0, kind 0.9973 -> 0.9979, sd rows 39 -> 32. Sensitive: one merged test gives 0x1c07
and flips the hitboxYOffset / drawY sums near line 1673. No effect: named tile-offset locals, unused reads (dropped
before hashing). Leave code: arms with loads, RMWs, calls or barriers; extra `imh` fields (dead `shl`); ~100 dead
locals (delta 7). Left: the tree call's argument order (original loads originX early into edx, ours late into eax),
display-only rows (masks, `[ebp*4-4+G]`, `0xbfff`). Probes `tid.py`, `m.sh`, `ta.py`, `tb.py`, `tp.py`, `wr.py` in `ag_rm13`.

2026-12-25, second pass (99.08 -> 99.25):

- A test of the tree's Y sum with two equal arms around `ownerIsPaletteIndex = 1` makes the crow `renderGM` call match.
  The same test on the X sum gives 99.13. The new cost is two loads of a slot that change place by one row each.
- Tree call, still open: a temporary copied into a coloured candidate does not move the scratch register pointer. The
  original fits only when both sums sit in eax without a step, each at its own argument, with the other five values
  going ecx, edx, eax, ecx, edx. An assignment, `?:`, barrier or inlined helper turns the sum into a candidate, but
  c2 then moves it in front of the whole argument list (already at `prelower`).
- Unit loop bottom, still open: the piece of `unitID` is coloured in round 33 with every cost 0 and takes eax by class
  order. The original's edx needs a cost on eax and ecx. The constant 36 does not give one.
- `tuple_dump.py` stopped after 400 blocks; this function has 1740 (the tree call is block 632).

2026-12-25, third pass (99.25 -> 99.32):

- The order of the nine initialised entry locals decides the entry stores and the slot reload order. A sweep of swaps
  and moves, scored with `--sbs -s` (slots visible), found the one order that fixes both. Scoring without slots hides
  wrong entry stores. It does not decide the register at the bottom of the unit loop.
- Named intermediate values (`rowX`, `waveStep`, `rowsLeft`, ...) take symbol numbers without code and flip the
  operand order of the cliff sum.
- Tree call, still open: without the `_ReadWriteBarrier()` in front of the tree block the call matches but for the
  ground offset, which then sits in ebp from the entity loop on.
- Tree call, solved (99.32 -> 99.93): the barrier in front of the tree block caused the difference. The offset only has
  to be forgotten on the paths that leave the second entity loop without a call, so the barriers now sit in front of its
  first three breaks. The test around `ownerIsPaletteIndex = 1` is gone and the crow call still matches.
- Left: `movsx` / `mov` / `test` at the bottom of the unit loop use eax, the original edx.

2026-12-25, fourth pass, unit loop bottom only (no gain, still 99.93). `next` is
`(int)(short)DAT_UnitsState.units[unitID].nextUnitOnTheSameTile`, `sync` is the syncStatus test with its break:

- Ours: the last region round cuts the bottom of `unitID` (assignment block and loop test block) off as one piece with
  c24=2 c40=16. It is worth a register, and with all costs 0 takes eax. The original's edx comes out when the piece is
  cut once more, per block: c24=1 and c40 at or below 0, so it is spilled, the load becomes a temporary and the rotation
  pointer stands at edx there. The next block's test then uses that temporary.
- Vanishing test on a value that sits in esi anyway costs nothing:
  `int const p = (int)(unitID * sizeof(DAT_UnitsState.units[0]));` with two equal arms on `p == 12345`. It leaves the
  piece joined (eax), also with three arms, `p > K`, `p < 0`, `&&`, and arms around the load, the break or `continue`.
- The same test on `int const p = unitID;` gives edx, but adds a load of `p` in front (3772 instructions) and swaps two
  reloads of esi and ebp. Both tests together keep that load and also move the entry registers (about 540 rows).
- `if (p > 12345) { } else { if (unitID > 0) continue; break; }` behind the break, `p` in esi: edx and 3771
  instructions, but `cmp esi, 0x3039` / `jg` stay and the `unitID != 0` test in front of the loop goes.
- Two equal arms on `unitID > 12345`: edx in one arm, but the arms do not merge (3773 to 3779 instructions).
- Address of `unitID` taken in dead code: about 1330 rows. `next` through a local, with or without its address taken in
  dead code, a separate loop variable, ten spellings of the loop test, while / do / for shapes, a copy of a constant
  held in a register: eax, or edx with more changes elsewhere.
- Unit padding has no effect: the base at 1 to 63 and at multiples of 64 up to 1984, the free esi test at 1 to 63, the
  other two edx forms at 16 shifts each. The code is the same at every shift.
