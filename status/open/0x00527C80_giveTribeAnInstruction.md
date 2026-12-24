# giveTribeAnInstruction (0x00527C80)

- Score: **99.7%**
- Source: `src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp`

## Status line

2,154 of 2,155 instructions and the size of the original (10,681 bytes). Open: the head of the wall arm's second loop (the original starts the counter in esi with xor and jumps over the reload, ours stores 0 and loads); in arm 21 the original reads the entrance's x again behind xyAreValid, ours keeps it in a stack slot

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

## Locals instead of reused parameters (2026-12-24): 69.7 -> 75.2, frame 0x24 -> 0x1c

The original writes other values into the parameter homes, but not because the source reused the parameters: at
0x528766 the cow owner goes to unitUID's home while ebx still holds unitUID (stored as the target row at
0x52888d). The stack packer gives a local the first parameter home it does not interfere with. So: `id` is the
target in every arm (no copy), melee count, destination pointer, owner, required count, areas, intercept
position and the rest are locals; one counter for all loops (the original's esp+0x10, 53 references); one pointer
for the destination entries; locals whose address is taken (intercept x / y, access tile) declared in the
innermost block, since they are live for their whole scope. That gives the original's seven slots with the
counter at esp+0x10, `this` at +0x14, the tribe pointer at +0x18 and in ebp.

Measured and rejected: an explicit `Tribe*` (the original's base is `this + tribeID * 820`, not `&tribes[tribeID]`:
`lea ebp, [eax + ecx]` and `[ebp + 0x5c]`); intercept y and the longest path half as one variable (-0.5); the
counter zeroed first in the man-siege arm (zero then lives in edi across the switch, which is the original's
structure with edx, but -0.6 in all); any order of the entry statements (no effect on the entry registers).
Assigning the owner to `unitUID` in the cow arm reads 0.5 higher only because it is wrong: the target row is then
the owner.

Behaviour, both listings of the full build compared operand by operand: 9 of the 13 jump tables lead to the same arms on every
index, the main switch on 24 of 36 (the others are arms whose first instruction differs), and three are paired
with the wrong table of ours by the tool (every `case` label and `switch` of the text is unchanged); 1797 of 1882
operands have the same origin, the 54 groups listed are stores in another order, the wall loop's 1 kept in a
register and rows shifted by alignment.

## Plain text, entry registers (2026-12-24): 75.2 -> 93.7

Single-file ratio 0.7620 -> 0.9450, 1,952 of 2,166 instructions equal in place (1,531). In steps:

- Without the three tests with identical arms: 75.6 in the full build (75.2 with them). What replaced them:
  0x5285b0 and 0x5285d6 read the member's type and state again after stores, which is stores through a `Unit*`
  and reads through the array; 0x528a1d (`cmp ecx, 22; je; cmp ecx, 70; jne`) is a two-case switch with one body.
- A goto into the middle of another case decides the colouring of the whole function. The siege case of the
  building attack ended in `goto setAttackBuilding` (a label inside the ranged case). With the five statements
  written out the compiler shares the tail itself, at the original's place (0x528c46 from 0x528ca0), and id,
  unitUID and the tribe pointer get edi, ebx and ebp: 0.7512 -> 0.8927. The ranged case of the unit attack with
  its own rabbit check instead of `goto checkRabbit` is needed as well (0.8915 with the goto, 0.9364 without).
- Entry order: target copies, the three zero locals, the two stores to the tribe, the size read last. The zero is
  then made while `this` is still in ecx and takes edx; the type takes ecx after `this` is stored. This has an
  effect only with the gotos gone: before that all seven orders gave the same code.
- `_interceptX` / `_interceptY` in a block of their own: their address is taken, so they hold their slots for the
  whole scope; the original reuses both (Y's is the path half's, 0x527feb and 0x528072). All four slots match.
- `_unitTribeIndex = 0` after `_maxPathHalf = 0` in the two unit attack arms: the counter shares the zero's
  register through the loop head (ebx) and is incremented after the unit's offset (0x52809b, 0x5284fe).
- Resets ahead of the target's offset (0x528263) and of the owner (0x528762); tile X stored in each branch of the
  building arm's second loop (joined by the compiler at 0x52900f, no `movzx eax, ax`).

Measured, no effect: a copy of id per arm; the target unit through `targetUnit->` everywhere or nowhere; a local
tribe pointer (lower); the counter passed as `index++` in the call; three positions of the reset and both orders
of x / y in the man-siege arm; arm-local entry coordinates and no casts in the engineers arm's calls; the catapult
case of the land arm with the shared body written out (0.78: the compiler does not share that one). `cmp cx, cx`:
eight forms, all fold or give `cmp cx, 30`.

In the full build three functions of other files read differently although none of their objects was rebuilt
(acquireShootTarget 100 -> 99.3, updateUnits 100 -> 99.7, getUnitStateTextParameterAndResourceType 99.96 -> 99.92,
processEntityDamageToUnit 99.26 -> 99.38): the rows are jump table addresses that reccmp shows as a number on one
side and as a placeholder on the other, which changes with the link layout.

## Loops, statement order, values that take a call's answer (2026-12-24): 93.7 -> 95.1

Single-file ratio 0.9450 -> 0.9738; 2,023 of 2,166 instructions are equal in place (1,952 before). One commit
per step:

- Man-siege loop and the second loop of the building attack are `while` loops: the size test in front of the
  loop is the loop's own (0x529acb compares the size with the zero's register; 0x528db5 with the reset behind
  the compare).
- The building attack walks the destinations by index. The pointer is then the compiler's own and gets its
  first value behind the guard (0x528dc8).
- Exit-siege: the engineer field of the cached state is stored before the member's type is read, and the tile of
  the fallback is read before the two spawn coordinates. Statement order is store and load order at a block end.
- Engineers arm: the engineer's area goes through the local (`scratchUnk`) that then takes the answer of
  calculateCanPlayerUnitsNavigateToAreaFromArea (`v = area; v = call(.., v, 0)`). A value written like this stays
  a candidate of its own and takes eax; a separate local or the expression in the argument list is folded and
  comes out of the scratch rotation one step off, which also moved the registers of the three arms behind it.
- Man-siege height test in one expression, `abs((terrain + building) - getTotalHeightAtTile(tile)) <= 16`: the
  call's answer is used in place (`sub edx, eax; mov eax, edx; cdq`, 0x529bd2). Through a local the compiler
  copies the answer away first.
- Disband refund: `startResources[RT_GOLD] += price` on the array element; with a pointer local the add went through
  a register (0x529ff7).
- Tower test of the building attack as a switch over BT_TOWER1 to BT_TOWER5: `add eax, -74; cmp eax, 4; jbe`
  (0x528d2e). The hand-written unsigned subtraction gave `sub eax, 74`.
- Man-siege head: the rally mode is cleared before the counter is reset. The tribe pointer is then loaded into
  ecx for the store (0x529a8b) and into eax for the size test (0x529ac7); with the reset first it was held in
  ebx across getRemainingRequiredEngineers and every scratch register of the arm was another one (15 rows -> 0).

Measured, not taken:

- `while` form in the wall arm's second loop, the ladder arm and the engineers arm (2 to 4 instructions fewer
  each), moat arm (same listing). Index form in the two unit attack arms (worse), ladder arm (same)
  and wall arm (same then, worse since the early exit, see below).
- The uid parameter itself as the engineers counter: 2 to 4 instructions more by effects in other arms only.
- Arm 21: the tunneler's area or the entrance x through a local that takes the call's answer (worse, 9 -> 22
  register rows), typed block locals, cast spellings (same listing).
- Tower test as two comparisons with the enum names (`cmp ax, 74; jl; cmp ax, 78; jle`).
- Wall arm, second loop. The original keeps a zero in ebp from 0x52945f over setDestinationForUnit and loads the
  destination pointer from its slot into ecx before and after the call (0x52943e, 0x5294b3); ours holds the
  pointer in ebp and has the zeros as constants. The two compete for ebp: with the destination tile read once
  (`(short)_wallTile` in place of the second `*(short*)entryField`) the zero wins and the pointer is reloaded as
  in the original, but the original does read `[ecx]` twice (0x5294bd, 0x5294bf), so that form is not it and it
  is not committed. Guard with the counter, while form, index form, the two statements around the first read
  swapped, `(short)*entryField`: no change. What is missing is a form with both reads in which the pointer counts
  for less; the counter's zero in esi at 0x5292a5 without a store belongs to the same question.

Still different at 95.1: wall arm second loop (above; 11 register rows and the loop head), ladder arm (4 rows:
tribeID in edx / ecx at 0x529534, the size in eax / edx at 0x52957c), arm 21 (9 rows: the entrance x is loaded
before the matrix row, and the navigation call's operands), `cmp cx, cx` in the engineers arm (ours `cmp cx, 30`
and one `movzx eax, cx` more), two slots in the exit-siege arm, the order of two loads (this and tribeID) in
front of the cow loop and the disband loop, which turns with unrelated edits because both candidates have the
same key.

The reading of the full build was 95.4 after the first seven steps and is 95.1 after all ten, although the last
three bring 19 more instructions into place. The jumps to the common exit at 0x52a156 are counted with their
distance: at 95.4 our function was as long as the original by two errors that cancelled (16 bytes more in the
wall arm's second loop, 16 fewer behind it), so about twenty of those jumps read as equal. With the man-siege
head right, ours is 32 bytes longer at the exit and they read as different. They come back with the wall arm.

Behaviour, both listings of the 95.1 build compared operand by operand: 11 of 14 jump tables lead to the same arms; the other three (0x5282f6,
0x52855a, 0x5287c8) are compared by the tool with a neighbour's table of another length (71 against 73 entries),
as three others were in the run on the 93.7 build, where these three were equal. 9 of 278 jumps and 7 of 1,960
operand groups are listed, all read: the two loads in swapped order, table addresses shown as placeholders,
padding, the inverted branch at 0x5290d8 and the `movzx eax, cx` of the engineers arm.

## An early exit in the wall arm's second loop (2026-12-24): 95.1 -> 96.8

Single-file ratio 0.9738 -> 0.9847; 2,046 of 2,166 instructions are equal in place (2,023 before).

The cause of the wall arm's second loop was the shape of one test. `if (pathTileUnk == 0) break;` and the rest
of the case behind it, in place of `if (pathTileUnk != 0) { ... }` around the rest. With the nested if the
destination pointer was worth a register for the whole loop and took ebp; with the exit first it is not, it is
loaded from its slot before and after setDestinationForUnit (0x52943e, 0x5294b3), and the zero of the four stores
and the argument takes ebp over the call (0x52945f). The whole block from 0x52943e to 0x5294f6 is the original's
now, and with it the registers of the ladder arm's first loop (tribeID in edx at 0x529534, the size in eax at
0x52957c), which followed from the rotation.

That the zero is the compiler's own and no variable was measured: a local set to FALSE and used in the four
places gives the same listing as the literal zeros.

Measured after that, no effect:

- Wall arm, head of the second loop (0x5292a5: counter started in esi with `xor`, no store, entry jump over the
  reload at 0x5292c0; ours stores 0 and loads at the top, as the original itself does in the building arm at
  0x528db5): guard with the counter, `while`, `for`, index form in all three loop forms, early exits for the
  destination test, the size test and `_meleeCount == 0`. The index form leaves the head as it is, but 15 more bytes
  of the function differ from the original with it, so the pointer stays in this arm.
- Wall arm, first switch (0x5290d8, `je` to the shared increment and `jmp` to the end; ours `jne` / `jmp`):
  `if (type != 35) break; _meleeCount++; break;` and the increment with its own break. Only a goto into the last
  case gives the original's pair, and that is not taken.
- Arm 21. The rotation says that three values take eax without a step in the original: the entrance x passed to
  xyAreValid, the entrance x read again for the tile (loaded after the matrix row, 0x52a07f), and the tunneler's
  area passed to the navigation call (0x52a109). Through the local that takes the call's answer the first and
  the third do so here as well (`lea eax` at 0x52a075 is then right), but the second read is still evaluated in
  front of the matrix row and takes a step, so the arm reads worse (9 -> 21 register rows) and nothing is
  committed. Operand order, a tile local, statement forms, locals as in the engineers arm (x then gets a stack
  slot): no change or worse.
- Engineers arm, `cmp cx, cx` (0x52996e). Every form in which the optimizer can see that both sides are the same
  value is folded away (the type twice, the local twice, an inline helper with the same argument twice, a local
  without a value: memory compare); only "local against the field read again" keeps a second compare, and there
  the local is known to be 30 and the copy in eax is tested first (`movzx eax, cx`). Early exits for the tests
  do not change that. The original's second compare has two operands that the optimizer did not know to be equal
  and that the register allocator put into one register.
- The two slots of the exit-siege arm in the earlier note were a reading error of my listing tool: the inner
  index is at esp+0x34 and the crew pointer at esp+0x30 on both sides.

Still different at 96.8: the head of the wall arm's second loop, the inverted branch at 0x5290d8, `cmp cx, cx`
with its `movzx eax, cx` in the engineers arm, arm 21 (9 register rows), and the order of the two loads (this,
tribeID) in front of the cow loop and the disband loop.

Ours is now 16 bytes longer than the original at the common exit (32 before): 7 bytes in the head of the wall
arm's second loop, the rest padding that follows from it and from the engineers arm.

Behaviour, both listings of the 96.8 build compared operand by operand: 4 of 278 jumps listed (the inverted branch at 0x5290d8 and the two jumps of
the wall loop's head) and 6 of 1,963 operand groups (the two loads in swapped order, table addresses shown as
placeholders, the counter's start, `movzx eax, cx`), all read. Of the 14 jump tables the tool pairs five with a
neighbour's table of another length this time (0x5280ec, 0x5282f6, 0x52855a, 0x5287c8, 0x52932a); each of them
compared equal in an earlier run and no case label has changed since.

## Engineers arm: the test that is always true taken out (2026-12-24, 97.0 -> 98.1)

The arm compared the member's type with itself as its last test, for the original's `cmp cx, cx` at 0x52996e. It did
not give that instruction: ours was `cmp cx, 30` with one `movzx eax, cx` more in front of the state tests, and the
function was 16 bytes longer than the original, so that every jump to the common exit had another distance. Without
the test the size is the original's, 10,681 bytes, and those jumps are right. What is missing is `cmp cx, cx` with its
`jne`, and the type is compared in memory instead of through cx (2,151 instructions against 2,155). A local for the type
gives the same bytes as reading it at its use.

## Frame 0x1c, tribe pointer in ebp, `id` in edi (2026-12-24, 70.8 -> 82.5; scratch `ag_tribe3`)

This section describes another text of the function, 589d5393be, which reads 82.5; the present one is described above.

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

## Engineers arm and arm 21 solved, xyAreValid visible (2026-12-24, 98.2 -> 99.7, 99.9 with the build line)

2,154 of 2,155 instructions and 10,681 bytes, the size of the original. Single-file ratio with the stack slots kept:
0.9851 -> 0.9919, with the build line 0.9928. With the line only the place at the end of this section is different
code.

**`cmp cx, cx` (0x52996e).** The original asks for the member's type twice. The first test is a `switch` with one
case: `switch (type) { case UT_E_ENGINEER: if (none of the seven states && type == UT_E_ENGINEER) ... }`. A `switch`
does not tell the compiler that the value is 30 inside the case, so the second test is kept, and a late pass puts the
register that holds 30 in place of the constant. With an `if` in front the second test is folded away. Tried: 78 forms
with ifs and inline helpers, 792 with a local against the field (`cmp cx, cx` only from two different address paths,
with a load too many), 270 with three reads, 432 forms of the first test (only the `switch` does it). The whole arm is
the original's now, registers included, and three scratch locals are gone.

**Arm 21.** The tunneler's area in a local in front of the navigation call puts the arm's registers right, as in the
engineers arm. The entrance is read in the order y, counter, x. Without the build line one pair is left: ours keeps x
in a stack slot over the call to xyAreValid, the original reads the field again (0x52a07f).

**xyAreValid as a header function** in `cmake/function-visibility.txt`, as it is there for its other callers. The
second read is then the original's from the same source. Reading the field twice in the source gives the same code with
the line, but 0.9807 without it, so the local stays. The 30 other callees were tried one at a time as well: none is needed.

**The disband loop is a plain `while`** without the test of the size in front of it. With the line this puts the last
pair of loads in the original's order, `this` and tribeID in front of the first arm's loop (0x527cf4). The first loop of
the wall arm or of the building arm written this way does the same, arm 21's loop does not.

**The inverted branch (0x5290d8)** in the wall arm's first switch, ranged types: `je` to the shared increment and `jmp` to
the end. The increment stands once behind the switch now: `break` counts the unit, `continue` leaves it out, and the
ranged types are written `if (type == 35) { break; } continue;`. With the increment inside the switch 65 forms gave the
same code or worse. (589d5393be has a `goto` onto the increment for the same two jumps.)

Still different: 0x5292a5, the head of the wall arm's second loop. The original starts the counter in esi without a store
and jumps over the reload; ours stores 0 and loads. The rest of the loop is the same. No change from:

- 128 forms of the guard and the loop, 54 of both loops of the arm together, 40 with the counter set to 0 up to four
  statements earlier or in a local of its own;
- the function's loops as `while` one and two at a time (190), every pair of neighbouring statements in the function
  exchanged (421).

Reading the destinations by index looks as good in a listing without stack offsets, but then the destination pointer and
the counter of the ladder arm and the building arm exchange their slots (0x34 and 0x38, 28 rows): judge this function with
the slots.
