# MenuItemActionHandler_InGameMenu_UnitSelectionAndControls (0x004348D0)

- Score: **99.7%**
- Source: `src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp`

## Status line

Register allocation and code layout differ; the 24 gotos left reach blocks the original shares, or leave a loop or switch where a break would run a test the original skips. The tactical power check, the unit attack checks and the retry loop with the cursor choice behind it read as the original, and the mouse button and command blocks sit where the original has them. a barrier before the break of the hit-box loop changes the predecessor order of the cursorState test block, so the wallAttackRange block gets a region of its own and reloads the unit ID from its slot as the original; three on cursorState around siegeUnitSelectedUnk = TRUE put it in the original's stack slot; the height sum is written in the original's operand order. Structure as the original in the unit compile. a barrier at the end of the unit control 22 arm keeps its call argument 1 in the constant register as the original. Left: register-only swaps

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22: 68.0 -> 70.3, 76 -> 16 bytes short)

Done:

- `outOfRange` (bool) and `setRallying` have their address taken in dead code (`if (false) { keepInMemory(&x); }`,
  msvc-backend.md "A local with its address taken in dead code keeps a memory home"). The original stores
  immediates to `outOfRange`'s byte and compares the byte in memory; it reloads `setRallying` from the stack before
  each of the 16 exit calls. The same for `rangeChecked` changes nothing.
- One of the five `(-(uint)(x) & 0xfffff49b) + 2916` masks (the one after the fourth `selectionHasNoRangedUnits`
  call) is the conditional `x ? -1 : 2916`: the original has `neg; sbb; and; add` there. All five as conditionals
  fix the three missing `sbb` but lower the structure (kind 0.9706 -> 0.9483; the sites share tails). Per-site
  results (kind / delta): none .9706/34, 1st .9479/38, 2nd .9687/29, 4th .9690/29, 2nd+4th .9672/32.
- The two helper declarations move the unit's symbol numbers; `cmake/unit-padding.txt` gives
  HandleWallTerrainMouseDrag.cpp 60 so that LobbyscreenStartButtonClick (later in unit_002) stays at 100%.
  `real_shift_sweep.py OUT --unit src/OpenSHC/UI/MenuItems/InGameMenu/HandleWallTerrainMouseDrag.cpp --before`:
  shifts 58-61 are good, 62, 63 and 0 are not. Redo this sweep after adding or removing a declaration here.

Left (quick_diff kind 0.969, delta 29; `quick_diff.py SRC -s --sbs`):

- Which constants hold a register. In the first part the original has 0x3d in ebx, 1 in ebp and writes 0 as an
  immediate (`push 0x0`, `cmp [..], 0x0`, `test r, r`); ours has 0 in ebp, 1 in edi and 0x6b in ebx. Later the
  original has 0 in edi and 0x6b in ebx (`lea ebp, [ebx - 0x6a]` for 1). Nearly all `test` / `cmp r, r` and
  `xor r, r` differences follow from this.
- The other two missing `sbb` (first and second mask site).
- A `setne al` of ours at source line ~525 where the original branches.

Idea: the zero may be pinned by a byte use the original does not have in a register form, or more locals have a
memory home; probe locals that the original reloads after calls with a real `&x` call first.

## Second pass (2026-12-22: 70.3 -> 76.3; delta 29 -> 21; 2828 instructions against 2827, 80 bytes long)

Tools used: `quick_diff.py ... --sbs` (side by side, source line in the last column) and a scratch filter that
drops the rows equal after registers are anonymised. The aligner mixes up the two wall attack blocks (they are
near copies), so a long "moved block" in the diff around the second one is not a layout difference.

Structure fixed (each one visible in the original's listing):

- **Keep positions loaded into registers first** (0x434e76 and the loop at 0x43500c: `mov eax, [y]; mov ebp, [x];
  mov edi, edx; sub edi, eax; ...`). MSVC folds a single-use load into the `sub`; a local that is used twice is
  a value of its own and is loaded. `int const keepX = ...; int const keepY = ...;` and the distance written
  `(tileX - keepX) * (tileX - keepX) + (tileY - keepY) * (tileY - keepY)` gives the original's order (y, then x).
  Tried and folded again: locals used once, function-level variables, the differences in both arms of the power
  test. A volatile read gives the loads too but makes the compiler reload the tactical power and the player
  index afterwards. An inline helper with the parameters used twice gives the same code as the locals, but its
  declaration changes LobbyscreenStartButtonClick later in the unit (100 -> 99.6, no padding shift repairs it).
- `rangeChecked = true` before the distance (the store still ends up between `cmp power, 3` and its jump).
- All five `x ? -1 : 2916` sites as conditionals: the original has `neg; sbb; and; add` at each. The mask form
  `(-(uint)x & 0xfffff49b) + 2916` has no `sbb`, and one mask plus one conditional in the second wall attack
  switch kept its TOWER case from merging with the default's block (one call pair too many).
- `unitCountOfSelection[...] <= 0` (was `< 1`: the original compares with 0 and `jg`).
- `(int)rallyCount >= 10` at both rally sites: the original compares signed (`jge`); the field is declared
  unsigned. If other functions show signed compares too, change the header instead.
- `if (currentGameMode != GM_SOLITARY) { lordMayAct = TRUE; }` (was an assignment of the comparison: `setne`).
- The case order of the two range switches (2916, 484, 121, 5625, 7225, 4900, default last).

## What decides the constants (traced with `color_probe.py`, full trace)

The four constants are whole-function candidates with keys around -1400 (0x3d: -86); none is served in the
first rounds. Every re-split round serves the best few pieces and stops when the callee-saved registers have
been handed out, so the pieces of the first part of the function (source lines 97-300) are served in rounds
10-13, in this order in ours: 1 (key -60), 0x6b (-68), the zero's piece of 60 references (-14), the
timeGetTime pointer (-46), `now` (18). 0x3d (-86) is next in line and finds no register left.

The original's registers there (edi timeGetTime, esi `now` then 0x6b, ebp 1, ebx the zero up to line 139 and
0x3d after it, the zero written as immediates) are what the preference order esi, edi, ebx, ebp gives when
`now` and the pointer are served before the 1, and 0x3d before the zero's big piece. The zero then finds every
register taken somewhere in its range and is cut into pieces of two or three references (`xor esi, esi` at
0x434aed and 0x434bc9).

Which piece is served when depends on the blocks far away: the first part changed three times in this pass
without being touched (moving `rangeChecked = true`, the keep locals, the mask sites). With `rangeChecked`
moved, the zero is already cut (ebx at the start, `test ecx, ecx`, `lea r, [r - 0x2e]` for 0x3d as in the
original), but 1 is in edi (original ebp), 0x6b in ebx (esi), 0x3d in ebp (ebx), and the pointer has no
register.

In the tactical power block (lines 295-445) the original has tileY in edx, tileX in esi, the power in ebx and
the temporaries in edi / ebp; ours has tileY in esi, tileX in edi, the temporaries in edx / ebx. tileY is
served after the lord distance temporaries (key 132 against 160 / 176) and finds eax, ecx and edx taken;
in the original it must have come before them. `color_probe.py --spill` lists its blocks: 366 benefit, 248
crossing penalties.

## Still open

1. The constants of the first part and of the command switch at the end (original: 0 in edi, 0x6b in ebx, 1 in
   ebp, cursorState in esi; ours: immediates, cursorState in memory). One exit call follows from it: case 4 of
   the command switch (0x4376a9) has its own `SetTribesPatrolButtonPressed` call in the original, ours jumps into
   another arm's copy because the stores before it are immediates and long enough to merge (17 calls against 16).
2. tileY before the lord temporaries (above).
3. The two attack cursor blocks of the ground attack (source lines 1446 and 1505): the original has the block
   once, after the first range test (0x4367d0), and the second site jumps back to it. Ours keeps both: the second
   stores 0x6b from a register, the first as an immediate, so they do not merge. A label on the first with a
   `goto` from the second moves the block behind the second site (a block comes after all its predecessors), so
   the two copies have to stay in the source.

## Third pass (2026-12-22: 76.3 -> 76.5; delta 21 -> 17; 112 bytes long)

- The manning count read from the unit each time (no local): `movzx; test ax, ax`, then the loop's bound
  sign-extended from memory, as at 0x435a15.
- The building under the cursor in an `int` local before the manor house test (`movsx; cmp eax, 0`, 0x436af9).
- The five towers as a `switch` inside the default of the building switch (`add eax, -74; cmp eax, 4; ja` is how
  a switch tests a range; the unsigned compare gave `sub`), with a `goto` into its default for the three
  conditions in front.
- `moatCommand == TRUE` (`cmp [x], 1; jne`).
- An explicit `break` after the inner switch of the fire ballista case: the shared `attackRange = -1` block
  then stays with the ballista's switch, where the original has it (the survivor rule in msvc-backend.md).

The remaining count differences (`cmp 301/298 test 114/117 xor 19/23 add 89/88 lea 16/15`, one call and its
push) all come from which constants hold a register.

`cmake/unit-padding.txt`: HandleWallTerrainMouseDrag.cpp 60 -> 106. The sweep's ratio does not tell the two
"good" codes of LobbyscreenStartButtonClick apart (both 0.9941; one is reccmp 100, the other 99.6): compare the
`code` field of the rows with the row of a build that is known to be 100 (`7638a0` here; shifts 26-34, 37-50, 58
and 59 for this source, 46 chosen).

## The chain behind the constants (2026-12-22, probes only, nothing of this is in the source)

Two probes moved the first part to the original's registers one step each. They show what has to be true at
allocation time; neither is a form to commit.

1. **`now` has to be a short candidate.** In ours `now` is one candidate from line 97 to its last read (the two
   `now - leftClickStartMoment` tests, lines 483 and 1741), key about -1500; its first piece is served after the
   timeGetTime pointer, the 1 and 0x6b, and gets what is left (ebx). Probe: the two late reads through a copy
   with a memory home (`DWORD startTime = now;` plus the dead `keepInMemory(&startTime)`). `now` then ends at
   line 127, has key 55, is served in round 2 and takes esi; the pointer follows into edi. That is the
   original (`mov edi, [timeGetTime]; call edi; mov esi, eax; mov [esp+0x2c], esi`). A plain copy without the
   memory home is merged back into `now`. Whole function with the probe: ratio 0.7283 against 0.7547, delta 20
   against 17, because of step 2.
2. **0x6b has to find esi free, and the zero's long piece has to find no register.** With step 1, 0x6b (lines
   144-301) is legal only in ebx / ebp: esi is taken at line 300-301 by tileY, which the original has in edx.
   So 0x6b takes ebp, the 1 takes ebx, and the zero's piece of 59 references (lines 144-295, 460, 508) gets esi.
   In the original 0x6b has esi, the 1 ebp, 0x3d ebx, and the zero is cut into pieces of two or three
   references.
3. **tileY before the lord temporaries.** `color_probe.py --spill` (it now prints the block's line offset
   from the function's first line): tileY has benefit 366 (60 + 30 + 20 at its three blocks before the loop,
   32 for each of the eight distance blocks of the unrolled loop) and 248 of crossing penalties, key 132. The
   lord temporaries of the loop have 160 and 176 and are served first: lordDx takes edx. With tileY at 161 or
   more it would take edx (eax and ecx are gone by then), tileX esi, lordDx edi, as in the original. Where the
   penalties are: 52 per loop iteration (the tests between the two distance blocks), 24 for the twelve
   `outOfRange = true` blocks of the unrolled loop (three per iteration, two candidates each, laid out after
   the loop), 20 for the blocks of the final test.

   Tried: tileX defined in identical arms of an arbitrary test (the arms do not merge, the test stays in the
   code, and the key falls to 114).

Next: find a form in which the `outOfRange = true` exits of the loop are one block at allocation time (the
original has one block at 0x434f28 that every such exit jumps to), then re-measure tileY's key.


Tried 2026-12-24 for the single `outOfRange = true` exit block: `goto tooClose;` at the three exits with
`tooClose: outOfRange = true; break;` behind the loop, and `outOfRange = true; break;` at each exit (no flag
test): both stop the unrolling of the keep loop (2678 instructions against 2827, delta 149). The flag and its
test at the end of the body are needed for the unroll.

Rows left in the unit compile (2026-12-24, register-anonymised; the jump table and import rows are listing
artefacts): the zero constant. The original keeps 0 in ebx from the double-click arm (line 1527:
`mov [doubleClickCandidateUnitID], ebx`) through the cursor-tile pass loop, uses it there (`mov [esp+0x30], ebx`,
`cmp ebp, ebx`) and re-zeroes it at the loop's back edge (`xor ebx, ebx` behind the three campground stores,
line 1613). Ours has the zero in edi outside the loop and a new `xor ebx, ebx` at the loop top (line 1548), with
`test ebp, ebp` for the `id > 0` test. Also line 1023: `mov [esp+0x1c], ebp` in the original, eax in ours.

## 2026-12-24: 95.7 -> 97.0

Three identical arms (tests on targetUnitID) around `doubleClickCandidateUnitID = 0` in the double-click branch:
the store of a register zero (`mov [G], ebx`) and a copy (`mov [G], edi`) go away; 2827 instructions as in the
original, delta 3 -> 2 (unit compile). Found by an arm sweep (scratch folder `usc3`) over lines 1521-1595 with
tests on targetUnitID / targetArea / cursorState; only lines 1521, 1527 and 1539 on targetUnitID gained.
The extra labels shift the unit's symbol numbers: `cmake/unit-padding.txt` HandleWallTerrainMouseDrag.cpp
115 -> 163 (real_shift_sweep --before, shifts 44-52 keep LobbyscreenStartButtonClick at code 7638a0 and
DisplayMapDescriptionAndAllocatePlayersToSlots at 8bfc28, both 100 in the build).

97.0 -> 97.3: a wider sweep (scratch folder `usc4`, lines 990-1620 and 1980-2030, tests on targetUnitID and
cursorState, 324 variants) found arms around `attackTargetUnitUID = 0` (targetUnitID tests) and around `id = -1`
in the siege check (cursorState tests); together 0.9091 -> 0.9123, same structure (delta 2, 2827 instructions).
Padding 163 -> 155 (shifts 36-44 relative to 115 keep the two later functions at their 100 codes).

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

Rest of the function swept too (scratch folder `usc5`, 574 variants): no 2827-instruction variant above 0.9123; arms
around the engineer-target stores near line 736 give 0.9139 but 2828 instructions and delta 3 (not taken).

Third full sweep on the 97.3 form (scratch folder `usc6`, 908 variants, tests on targetUnitID / cursorState): no
2827-instruction variant above 0.9123; the best raw ones (0.9149 at line 1446, 0.9146) have 2828-2830 instructions and
delta 3.

Fourth sweep (scratch folder `usc7`, 908 variants, tests on clickStarted / id): no 2827-instruction variant above
0.9123; best raw 0.9149 at line 1446 again (2828 instructions).

### Read-write barrier sweep (2026-12-24, 97.3 -> 97.4)

`_ReadWriteBarrier()` in front of / behind every statement (1150 variants, scratch folder `rwb/usc`): the only gain at the original's 2827 instructions is behind `combatUnitID = DAT_UnitsState.selectionContainsCombatUnit(1);` in the unitControlMode 5 arm (0.9123 -> 0.9126, kind and delta unchanged); full build 97.3 -> 97.4 (normalized 84.3 -> 83.8). Taken.

Byte-sized vanishing tests (2026-12-24, `(char)(v) == n` in place of one existing test, scratch folder `byte`): any one of the eight targetUnitID / cursorState tests byte-sized: identical code or worse (0.9098 at 2827, 2811 instructions for the first).

### attackRange2 in eax (2026-12-24, 97.4 -> 97.6, subagent, scratch folder `ag_usc`)

The `attackRange2 = 2916;` case of the groundAttackRange switch in three identical arms behind `(int)unused > 12345678`
/ `> 87654321` (cursorState tests do the same): attackRange2 takes eax as in the original; unit 0.9126 -> 0.9155, same
structure. Padding 155 -> 209 (real_shift_sweep --before, shifts 2-3 and 50-58 keep LobbyscreenStartButtonClick at
7638a0 and DisplayMapDescriptionAndAllocatePlayersToSlots at 8bfc28; shift 0 gave Lobby 99.6).
Left (agent): the spill store of combatUnitID before the test at line ~1294 (the barrier at ~1296 orders it; moving the
barrier fixes it but unshares the mouseRayBuilding load), the missing `mov ebx,[esp+0x1c]` reload at wallAttackRange,
the `mov edi, eax` copy in the double-click arms (tests on targetUnitID keep it alive; other tests move the zero into
edi), the zero at the loop head (InsertAdditionalSplits: a block joins its predecessor's region only with a free register
no block of that region uses; the loop head has only ebx free). Ruled out: ~150 arm variants on combatUnitID /
cursorState / targetUnitID / unused over lines 1024-1490, six barrier positions, a rayBuilding local, loop forms.

### Loop-head zero and the wallAttackRange reload (2026-12-24, 97.6 -> 98.1, subagent, scratch folder `ag_usc2`)

Two identical arms (`targetUnitID > 12345678`) around `id = selectionContainsCombatUnit(1)` (~line 1187): in round 2 of
InsertAdditionalSplits the pre-loop blocks were in a region already using ebx, so the loop head opened its own and
re-zeroed at the loop top; the arms move the region border (confirmed by forcing the regions in cdb). Three identical
arms on cursorState around `unitType = units[combatUnitID].unitType` at `wallAttackRange:` put that block in a new region
in round 7, so combatUnitID is reloaded from its slot after the goto (two arms are not enough). The double-click arms
are gone (the copy they fixed is gone with the loop fix). Unit compile delta 2 -> 0, kind 0.9993, 2827 instructions
(raw 0.9155 -> 0.9059 by register swaps; the build went up). No labels added; Lobby / DisplayMapDescription unchanged.
Left (real): store order at ~1193 (edi/ebp swap side effect), spill store order at ~1298, global load order at ~2040.
Ruled out: arm ranges around 1185-1188, an arm sweep 1170-1275 (141), keepInMemory on selectionArea / targetArea, new
constants, `<` tests, other double-click test variables, a full targetUnitID / cursorState arm sweep (~1050) up to 1483.

### Slots and a load order (2026-12-24, 98.1 -> 98.5, subagent, scratch folder `ag_usc3`)

Correction to the section above: the three cursorState arms at `wallAttackRange:` only leave a dead `mov eax,[esp+0x14]`
(the 2827th instruction); combatUnitID stays in ebp (the earlier check anonymised stack offsets). Forcing a new region for
that block in InsertAdditionalSplits round 6 (0-based) under cdb gives the real reload; the only source forms that do it
cost instructions (arms around `cursorState = -1` at ~1202: 2827 but delta 8).
Fixed: line ~560 written `terrainOrClimbHeight + buildingHeight` (loads +1744 then +1742 as the original); three
cursorState arms around `siegeUnitSelectedUnk = TRUE` (~1374) add two references, so it takes the original's slot
(swapped with the slot of targetArea / buildingTarget / secondPass; ~17 slot rows incl. the entry stores). Real rows
(register-anonymised, offsets kept) 25 -> 8. Padding 209 -> 266 (shifts 5-6 and 53-61 keep Lobby and DisplayMap).
Left: the wallAttackRange reload; store order at ~1193 (units[targetUnitID] row offset, key 32, coloured after
attackRange, key 60; arms around targetArea / selectionArea give delta 5-23); spill store at ~1300 (removing the barrier
at ~1302 fixes it but moves the one at ~1027). Not real: the ~2042 load order (filter misalignment), ~1478 register-only.

### wallAttackRange reload (2026-12-25, real rows 8 -> 6, build 98.5 (normalized 79.8 -> 83.4), subagent, folder `ag_usc4`)

`_ReadWriteBarrier()` before the `break` of `if (!mouseRayBuildingID || buildingTarget) break;` in the hit-box do loop
(~676); the three cursorState arms at the label and the barrier behind `combatUnitID = selectionContainsCombatUnit(1)` in
mode 5 are gone (mode 5 uses esi, its spill store lands after the test as the original). Mechanism: in
InsertAdditionalSplits round 6 group 1 never holds an ebp user; letting the wall-test body after the loop (~1022) skip its
group-1 predecessor (cdb, skip_pred.py) joins it to group 4 (loop end, uses ebp), the unit checks open their own group and
the label is split from the mode-5 edge; the barrier changes the predecessor order of the `cursorState == -2` test block.
New row: `push 0x1` at ~1509 (mode 22 `selectionContainsCombatUnit(1)`; original `push ebp`), from the barrier form (the
pure cdb change does not have it). Left: the store order at ~1193. Ruled out: barriers around the goto / label, 1150
barrier positions without the arms, 340 on the best variant, do-while / goto rewrites of the condition, arms around the
mode-22 call, arms around targetArea / selectionArea (delta 6-22). Padding unchanged (Lobby / DisplayMap still 100).

### selectionArea store order (2026-12-25, unit real rows 6 -> 4, kind 1.0, build 98.5 unchanged, subagent, folder `ag_usc5`)

`_ReadWriteBarrier()` behind `selectionArea = ...PathConnectionLayer[units[id].tile];` (~1198) puts the selectionArea
store before `push ebx` as the original. Left: (1) the registers at ~1193 stay swapped (one reload row at ~1201: ours
reloads targetArea, the original selectionArea): attackRange (key 60) is coloured before the targetUnitID row offset (key
32); ebp and edi cost the same for attackRange, edi wins by class order; the row offset would need about +29 (its key is
+74 from uses, -42 from blocks it crosses unused). (2) `push 0x1` at ~1509: with the hit-box barrier the constant-1
piece covers line 522 to the mode-22 block with 25 refs up to IAS round 6; round 7 splits it into 526-1306 and 1355-1424
and the mode-22 push loses its piece; without the barrier 1349-1418 is a piece of its own from round 3 and the
526-to-mode-22 piece keeps ebp (pieces.py on --spill output). Ruled out: arms around 1202-1206 (3/5/7 arms on
targetUnitID / cursorState / unused), attackRange ternary rewrites, arm sweeps around the mode-22 block (120) and the
constant-1 uses at 526-549 (54), barriers before the other do-loop exits, barriers at every statement in <600,
1030-1250, 1530-end (813; only ~1198 helps). The mode-5 statements (1303-1308) were not really tested (shifted lines).

### push ebp in mode 22 (2026-12-25, 98.5 -> 99.0, subagent, scratch folder `ag_usc6`)

`_ReadWriteBarrier()` after `if (mouseDy * mouseDy + mouseDx * mouseDx > attackRange) goto moveToTile;` at the end of the
unitControlMode == 22 arm. Found by running skip_pred.py on every block-joins-predecessor step of IAS rounds 5-7 (~375
runs): only round 6 (0-based), the attack-cursor block at function line 1466 (source ~1549), changes the push; in base it
joins group 6 (new at the mode-22 range test); skipping that predecessor puts it in the unit-control-test group and the
constant-1 piece keeps ebp. The barrier gives the fall-through edge its own block (predecessor order), the same lever as
the one at ~676. Ruled out: the other skip choices in rounds 5-7, the barrier in a new else only (2828, delta 1). Real
rows 4 -> 3 (left: the register swap at ~1204; ~1302 and 2659 are filter rows). Padding unchanged.

### Store block at ~1204 (2026-12-25, 99.0 -> 99.7, subagent, scratch folder `ag_usc7`)

Removed the two targetUnitID arms around `id = selectionContainsCombatUnit(1)` (~1193; the loop-head zero stays right,
the later barriers took that over) and the barrier behind `selectionArea = ...` (identical code without the arms). Cause
(color_probe + cdb force_legal.py): after the round-3 split the targetArea and selectionArea pieces can each use one
register and the higher key gets it; targetArea's key was +6 (def) -3 -3 (the two arm blocks crossed unused) -5 (the
separate 1198 block) +6 (use) = 1 against 16. Without the arms targetArea takes ebp as the original. Other arm placements
lose structure (delta 5-16). Padding 266 -> 272 (shifts 2-10 keep Lobby and DisplayMap). Left: register-only scratch
swaps (ecx/edx) and a register-only order block; no real row in the unit compile apart from filter rows.
