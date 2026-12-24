# giveTribeAnInstruction (0x00527C80)

- Score: **86.6%**
- Source: `src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp`
- Best raw score kept in `status/best-raw/0x00527C80_giveTribeAnInstruction.cpp` (see its header and README.md there)

## Status line

(counted: 86.3 since the engineers arm reads its entry y into an int local, one movsx load as in the original, delta 11 -> 10, 2157 of 2155 instructions; best raw form in status/best-raw) frame 0x1c and the entry registers are the original's; the second-loop counters of the attack arms have the original's register piece through an explicit default break in the unit-type switch, the unit id and the access flag share one local so the stack slots agree, the tower range is a switch (kind 0.9847, 4 branches landing elsewhere). Open: the zero in ecx against edx at entry, early loads of the instruction type, the wall arm's second loop and constants, cmp cx, cx in the engineers arm, reloads at the man-siege arm entry

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Recovered from a cut-off agent (2026-12-22: 66.3 -> 66.4; delta 59 -> 44, kind 0.9227 -> 0.9351)

The agent ran out of usage before reporting; its seven variants were scored afterwards and `v5.cpp` is applied
(the push / pop count of the frame is now the original's but for the eight pops of two missing exits:
`pop 80/72, ret 20/18`). Still open by the counts: two exit blocks (`ret 20/18`), `jl 23/19` against `jg 3/6`
(compares written the other way round), `xor 39/43`, `cmp 219/213` against `test 27/30`. Its slot probe
outputs (`base.slots`, `v6.slots`) and edit scripts (`e3.py` .. `mk6.py`) are in its scratch folder.

## Agent pass after the restart (2026-12-22): 66.4 -> 66.7, delta 44 -> 33, kind 0.9351 -> 0.9500

Applied (scratch `ag_tribeinstr/v12.cpp`, full list in `findings.txt` there):

- four loops as `do { } while (index < size); return TRUE;` in place of an early return inside `while (true)`;
- siege and engineers arms: the counter is `++` after the call and `--` in the arm that sends the member off
  (original `sub [counter], 1`); the second index variables are gone;
- `_tileY6`..`_tileY10` as `short`, `_x` / `_y` of the engineers arm as `int`, the wall tail like the building
  tail;
- ladder state as `*entryField != 0 ? MOVE + 2 : MOVE` (`setne` + `lea r, [r + r + K]`), ladder x read at the use;
- moat area in an int local with the cast on the layer read; building half width without the `(short)` cast;
  pitch unit type in an int local.

Variable model the original shows (not applied, `v13.cpp` / `v14.cpp`): slots are [0x10] entry copy of `id` plus
every loop counter, [0x14] `this`, [0x18] tribe pointer, [0x1c] `_ramOrHorse`, [0x20] access point flag plus unit
ids saved across calls, [0x24] saved value, [0x28] entry copy of `unitUID`. `id` and `unitUID` are the target and
y in every arm and are assigned only in the fill-moat arm; counters, destination pointer, owner and the x
coordinates are locals that take over the dead parameter homes. Written that way the frame is 0x1c as in the
original and the with-offsets register score goes from 0.84 to 0.87, but the tribe pointer
(`this + tribeID * 820`) gets no register anywhere (original ebp; edi = id, ebx = unitUID). That key order is the
next task; `v14.color` is the colouring dump.

Tried, not better: re-tests through a cast (CSE is by address); the two gotos as second copies of the block (the
copies do not merge while the tribe pointer sits in different registers; retry once it is in ebp).

Still open: the second loop of arm 2 (0x5285a7 to 0x5285f2) re-reads unit type and state and uses zero
immediates; `cmp cx, cx` at 0x52996e; constants 0 / 1 in registers in the first wall loop; the tower range at
line 1050 is a switch (`add eax, -0x4a`); disband computes its pointer after the add and leaves it dead.

## Memory-home scan (2026-12-24, 69.7 -> 70.1; delta 31 -> 30)

Every one of the 253 plain locals with its address taken in dead code (scratch `memscan.sh`, `mem/gti`): two
change anything. `_destY2`: delta 30, kind 0.9549, raw 70.1 (applied). `_siegeCrewIndex`: delta 30, kind
0.9540, raw 69.8. Both together: raw 70.3 but delta 31 and kind 0.9533, so not taken (structure first).
The symbol count has no effect on this function (all 64 shifts give the same code).

## Agent pass on the tribe pointer (2026-12-24: 70.1 -> 70.3, delta 30 -> 23; scratch `ag_tribe2`)

Applied: the arm 2 tail store (`attackRepathCountdown = ...`, line 739) in three identical arms on
`(int)tribeID`. The arms do not vanish completely: one `cmp [esp+N], K; jg` stays in front of the store, and
that keeps the tail apart from the arm 1 copy, so the exit block the original has is back (pop 80/80, ret
20/20; kind 0.9576, delta 23). It is a workaround: the pointer is still loaded into ecx at the latch and
reloaded (edx) in the tail, where the original has it in ebp from the latch on.

Traces (`base.color`, `base.spill`, `base.uses`, `base.uses8`):

- The tribe pointer is candidate c15, a compiler temporary with first-round key -894. Round one ends with
  valueUnk in edi, unitOrTileUnk in ebp (both key 720), the disband arm's target offset in ebx and the unit
  offset temporaries in esi, so c15 is only coloured as re-split pieces.
- In the final tuple stream the latch and the tail each load it from memory (`733 mov t, [c15]`,
  `739 mov t, [c15]`; arm 1 the same at 491 / 497). Per-block costs are the same shape in both arms, so keys
  alone do not separate arm 2 from arm 1.
- The original's guard skips the loop straight to the tail with ebp still valid; inside the loop ebp goes to
  the tile x and is reloaded at the latch, the counter is reloaded into ebx at the latch. Ours has a split
  between latch and loop head and between latch and tail that the original's arm 2 does not have; what
  creates it was not found (`InitialSplitPoints` does not look crowded there, `InsertAdditionalSplits` not
  decoded).

The variable model on the current source (`m13.cpp`, `m14.cpp`): the tribe pointer now does take ebp at entry
and in most loops, frame 0x20 (ours 0x28, original 0x1c), but kind 0.9524 / delta 48 and id / unitUID in
each other's registers. Not taken; the form to return to for the frame.

No gain: the second loop as while / for / goto / `for(;;)` with break (same code); the tail inside the loop or
duplicated behind it; the counter's spelling or identity; three arms around the counter (best delta 29 at a
lower ratio) or the latch condition (worse); arms on line 735 (delta 26).

Open lead: arm 2's second loop is where the original "knew less" (unit type and state re-read behind short
stores, zero immediates, `mov eax, ecx` before `cmp [eax+4], 0`): stores through a computed `short*` like
`huntedByField` may explain those and the pieces.

### Follow-up on the open lead (2026-12-24, no gain; scratch `ag_tribe3`)

In arm 2's second loop the original loads the destination cursor once into ecx (`mov ecx, [home]; mov eax,
[ecx]`), keeps it and reads the second field through a copy (`mov eax, ecx; cmp [eax+4], 0`). With ecx busy
the unit type is re-read from memory and no zero register exists (immediates). Ours reloads the cursor for the
second read, keeps the unit type in cx and a zero in eax. So the missing piece is a register piece of the
cursor between its two reads.

Same code as before: the cursor read through a pointer local (six forms), the cursor as a local of its own
instead of `id` (four forms). Worse: the unit accessed through a `Unit*` in that loop (all accesses: delta 26;
stores only: ratio 0.7506 but delta 24 and seven mov too many); two or three vanishing arms on the first read
with three test variables (more rows).

## The cleared targeting type through a short pointer (2026-12-24, 70.3 -> 70.8, delta 23 -> 22)

`short* const targetingField = (short*)&units[id].targetingType; *targetingField = 0;` in the clear arm of arm
2's second loop. The store may alias, so the unit type is no longer kept in cx across it and the lord test
reads it from memory (`cmp word [esi+G], 0x37`), as in the original. A cast in place (`*(short*)&... = 0`) or
`(&units[id])->` does nothing; a `Unit*` local or the existing `huntedByField` give the same code as the
pointer local.

Still there: ours has a zero in eax (`xor eax, eax`; `cmp [edx+4], eax`, `mov word [..], ax`) where the
original has the cursor copy in eax (`mov eax, ecx`) and immediates, and the melee-state compare sits in front
of the destination stores.

## Symbol padding at the function top: no effect (2026-12-24)

1 to 40, 64, 128, 256, 512, 720 and 1024 dead zero-initialised locals at the top of the function (unit
compile): same code at every count, or slightly worse at the large counts. Declaring single locals zeroed at
the top (`hoistsweep.sh`) or adding a zero initialiser to one declaration (`initsweep.sh`) found nothing
beyond what is committed.

## Frame 0x1c, tribe pointer in ebp, `id` in edi (2026-12-24, 70.8 -> 82.5; scratch `ag_tribe3`)

Standalone compile: ratio 0.7509 -> 0.8459, kind 0.9733, delta 22 -> 11, 2160 instructions against 2155
(was 2165), frame 0x1c, 146 register-anonymised differing rows (was 240), 13 branches landing elsewhere
(was 24). Entry registers are the original's: tribe pointer ebp, `id` edi, `unitUID` ebx, size esi.

Source shape:

1. Frame: `id` stays the target in every arm; the counter / destination cursor is a local
   `countOrDestination` that takes over `id`'s dead home (0x20). The last slot was `_destY2`: its dead
   address-taking interferes with every stack colour, so `colorElemental` opened a colour for it alone.
   Without that hack the frame is 0x1c.
2. Pitch-ditch arm: one body behind `a || b`. With two copies the constant 10 took ebp in that arm and the
   tribe pointer lost it.
3. Rabbit check and attack-building setup: the statements written out in both arms. The tail merge keeps the
   first copy, so the later arm jumps backward as in the original; a label plus `goto` puts the shared block
   behind the later arm.
4. Wall arm, ranged case: `if (instr == 35) goto countWallMember; break;` with the label on the melee arm's
   `countOrDestination++` gives the original's `je; jmp latch`.
5. `attackAtTileX` stored in each arm, not through the shared short scratch (an extra `movzx eax, ax`).
6. `unitIndexUnk = 0` in arms 1 and 2 behind the last use of the target-unit offset.

Allocation (three identical arms, tests and arms vanish):

7. on `id` around `unitInstructionType = 0` in the man-siege loop: there the crew `y` (key 312) was coloured
   before the `id*1168` temporary (key 305) and took esi, the temporary took edi and blocked `id`;
8. on `(int)tribeID` around `targetBuildingUID = unitUID`: a `unitUID` piece (key 37) was served one point
   ahead of the tribe pointer piece (key 36) and took ebp;
9. two more places found by sweep: `unitIndexUnk++` in arm 2's second loop and `_buildingUID = buildings[id].uid`.

Removed: the single-store arms on `id` (arms holding one store are merged before allocation, identical code)
and the `rallyMode` arms in the pitch arm. The tail arms on `attackRepathCountdown` stay (pop 80 / 76 otherwise).

The entry allocation hangs on one-point key differences; `ag_tribe3/n/evs.sh` prints an `ETU` signature
(id edi, tribe ebp, unitUID ebx) per variant.

Still open:

- second-loop counter of arms 1 and 2 (and the wall arm's second loop): the original keeps it in ebx / esi
  (`xor ebx, ebx` ... `add ebx, 1; mov [0x10], ebx`, reload at the latch); ours stores at init and loads into a
  scratch register at the head. Region-cut arms did not produce it;
- entry: `tribeID` keeps a piece in edx, so the zero is in ecx (original edx) and the instruction type loads
  straight into eax (original ecx plus `lea eax, [ecx - 3]`);
- stack slots [0x20] / [0x24] exchanged (19 rows): the opener of that colour must weigh more than 9;
- pitch arm: counter in ebp and tribe pointer from memory, the original the other way round;
- wall path call: the tail merge takes fewer pushes (area in ecx, original edx);
- unchanged: `cmp cx, cx`, the tower range `add eax, -0x4a`, zero registers in arm 2's second loop and the
  wall arms, constant 1 in ecx in the first wall loop.

No gain: region-cut arms on the counter (ratio 0.824, delta 15-22); slot-weight arms on the access flag's
stores (0.69-0.84); unit-id locals merged (identical); dead address-taking of `unitUID` (0.72-0.75, `id` loses
edi); a third sweep of 705 single arm places (nothing adds); one more arm place `x4` (0.8491 but delta 14).

## Second-loop counters through `default: break;`, slots, tower range (2026-12-24, 82.5 -> 86.3; scratch `ag_tribe4`)

Ratio 0.8459 -> 0.8799, kind 0.9847, delta 10, 2157 of 2155 instructions, differing rows (`--sbs -s`)
176 -> 96, branches landing elsewhere 13 -> 4, entry signature kept. Best raw 86.6 (delta 11, 2158) is in
`status/best-raw`: it lacks step 6.

1. **Second-loop counters of arms 1, 2 and the wall arm: an explicit `default: break;` in the loop's unit-type
   switch** (alone 85.7). `InsertAdditionalSplits` (0x10b15d50): in block mode a block joins the region of its
   first predecessor that already has one and shares a free register; uncolourable candidates are cut at
   region borders. The block the loop body ends in listed the lord `break` (a body block) first, so the latch
   went into the body's region and the counter was cut between latch and head. Explicit breaks are listed
   latest-in-source first, so a `default: break;` puts the dispatch block first and the latch joins the head's
   region: `xor ebx, ebx` ... `push ebx` ... `add ebx, 1; mov [0x10], ebx`, reload at the latch, no init store.
   The same defaults fixed the pitch arm (tribe pointer ebp, counter in memory), the disband arm and the arm 2
   tail. Other switches are neutral with a default, except the wall arm's first loop (loses the entry).
2. **Slots [0x20] / [0x24]: one local `unitIDOrFlag`** for the member unit id of the attack-unit, shoot-unit
   and man-siege arms and the access-point flag of the building and wall arms (weight 12, ahead of
   savedValueUnk at 9, behind _ramOrHorse at 13). The crew id stays separate (with it: weight 14, wrong side).
3. **Tower range `add eax, -0x4a`: a `switch` on the building type** (BT_TOWER1..5, `return TRUE`).
4. Rebalancing arms for 3: three vanishing arms on `(int)tribeID` around arm 1's `attackTargetIsRabbit = 1`
   bring the entry signature back (129-variant sweep); the disband price then sits in tribeID's home.
5. **Disband dead `lea`**: `startResources[15] += _disbandPrice;` on the field instead of a pointer local.
6. The engineers arm's entry y in the int `_y`: one `movsx` load, minus one instruction (raw -0.3: one
   `mov ecx, [this]` moves relative to its pushes in the man-siege arm).

All six earlier arm places are still needed.

Still open:

- entry: the zero candidate (key 82, legal ecx / edx) is served before tribeID's piece (key 27) and takes ecx;
  the original has the instruction type live in ecx past the `lea eax, [ecx - 3]`, ours gives it a piece
  (key 8) that dies at the lea;
- early loads of the instruction type (`mov ecx, [0x34]` behind the loop exits, per case): that candidate is
  cut by `InsertAdditionalSplitsOne` (0x10b16720); the wall path call's tail merge follows from it;
- wall arm: second loop init (`xor esi, esi` plus `jmp` over the head reload), unit id ebx against ebp,
  constants 0 / 1 in registers in the first loop;
- `cmp cx, cx` in the engineers arm plus an extra `movzx eax, cx` (four more spellings fold);
- man-siege arm entry: the original reloads the tribe pointer and unitUID and has the zero in ebp;
- smaller: fill-moat store of unitUID to its home, the arm 2 melee compare in front of the destination
  stores, scratch order of `this` / tribeID in front of three calls.

No gain: tower range as two compares (delta 16); `continue` for the lord `break` (identical); defaults on the
outer and nine other switches (identical); merging unit ids without the flag (slots unchanged); arms to raise
_ramOrHorse (do not vanish); removing the `_buildingUID` arms (delta 10 but 100 rows).
