# giveTribeAnInstruction (0x00527C80)

- Score: **70.8%**
- Source: `src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp`

## Status line

frame 0x24 vs 0x1c: id and unitUID are themselves the target and y in every arm and their homes are taken over by locals; written that way the frame is right but the tribe pointer gets no register (original ebp). Open: arm 2 second loop re-reads type and state, cmp cx, cx in the engineers arm, constants 0 / 1 in registers in the wall loop, the tower range switch; vanishing tests found by the sweep; _destY2 in memory through a dead address-taking; the second repath tail kept apart from the first by three arms (pop and ret counts equal, delta 30 -> 23; one compare of the arms stays); arm 2 clears the targeting type through a short pointer (the unit type is read again behind it, as in the original)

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
