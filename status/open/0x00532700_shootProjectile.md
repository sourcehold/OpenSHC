# shootProjectile (0x00532700)

- Score: **99.7%**
- Source: `src/OpenSHC/Map/Units/UnitsState/shootProjectile.cpp`

## Status line

unit compile exact (309 instructions, every register); the ballista call's argument registers come from the row index being a register candidate (six identical copies of the call behind five vanishing tests); left in the build: see the open note

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/shootProjectile.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/shootProjectile.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/shootProjectile.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   207 jmp      ->   289 movsx edx, word ptr [esi + 0x6cc]  ours   216 ->   298 push eax                           src 128
target  orig   229 jmp      ->   298 push eax                           ours   229 ->   289 movsx ecx, word ptr [esi + 0x6cc]  src 137
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21)

One register tie, and a tail merge that follows from it:

- In the ballista / fire ballista call (source line 180) the original loads targetZ into edx and targetY into ecx;
  ours has them the other way round, through the whole argument sequence.
- The last nine instructions of that sequence are therefore equal to the horse-archer arm's in the original and to
  the other-shooter arm's in ours. `FgTryTailMerge` cuts the arm that matches: the original cuts the horse-archer
  arm (jmp at line 128 to the ballista tail), ours the other-shooter arm.
- With the registers of that one call swapped the function would be at 100%.

## Tried, no effect

- Unit padding 0-63 (`real_shift_sweep.py --unit ... --before`): 0.9385 at every shift, so not the symbol binning.
- In the ballista arm: a `(void)` read, the two other orders of the height sum, a local for the height, `(short)0`.
- Unused locals at the top of the function (one to three).
- The trebuchet arm as one call with `?:`, with a local, or reading `this->units` instead of the global: worse
  (0.85-0.87).

## Idea not tried

The horse-archer and other-shooter arms alternate ecx-first / edx-first, so the choice follows the order in which
the temporaries are numbered. Changing the number of temporaries in the boiling-oil arm (between the two), or the
order of the `else if` chain, may flip the last arm.

## Recovered from a cut-off agent (2026-12-22, source unchanged)

The agent ran out of usage before reporting; its 20 variants were scored afterwards. None ranks above the
source (delta 0, kind 0.9709, ratio 0.9385). `z5.cpp` has ratio 0.9952 in the unit compile but one `movsx` too
many (delta 1) and measured 92.9 against 93.2 in the build; it shows that the register tie of the status line
can be broken, at the cost of that conversion.

## The agent's findings after it was resumed (2026-12-22, source unchanged: 93.2%, delta 0, three hunks)

**Where the tie sits.** In the ballista / fire ballista call the original loads targetZ into edx and targetY
into ecx; ours starts with ecx, and everything else follows, including which arm the late tail merge cuts. In
ours (`color_probe.py --uses-full`) the row index of that block is a rotating temporary and always gets edx
(eax holds unitID, ecx `this`); targetZ comes right after it and gets ecx, since `this` is dead after the `lea`.
The original's argument sequence is, register for register, the horse archer arm's sequence minus its first
temporary: the original consumed one rotation step between the index and targetZ that left no instruction.

The rotation runs forward in tuple order (checked on the boiling oil block: edx, eax, ecx). Because the index
temporary sits right in front of the disputed one with a single scratch register free, it resets the rotation:
the source order of the arms cannot move this tie, only a step between the two can.

Closest forms, neither taken (both have one instruction more, and the first changes the logic):

- the last argument as `shootTargetedUnit`: ratio 0.9952, one hunk; the extra `movsx` takes ecx and the rest of
  the arm is the original's (evidence only).
- three identical arms behind a memory-memory test (`uid == targetUID`) and a second test: every register and
  the tail merge are the original's and both `cmp` are deleted after the late merge, but the first test's load
  stays as a dead `mov ecx, [esi+0x6ac]` (scratch `ag_shoot/x1.cpp`, ratio 0.9984).

No effect or worse: single-use named locals in the oil and the ballista arm; the call in two identical arms;
ballista and fire ballista as separate arms (the constant is propagated into each); three arms with
`cmp mem, imm` tests (nothing stays, no rotation step); a named `z` local in front of the arms (forwarded);
tests on the parameter itself (the arms no longer merge); tests through the global unit (the index becomes a
candidate and takes eax).

Not done: comparing the `FOLD` / `FV` lines between variants, and named locals in the other arms.

Open: a form that consumes one rotation step between the index and targetZ without leaving an instruction.
All variants: `ag_shoot/mk.py`, `run.sh`, `findings.txt` in the scratch folder.

## c2 debugging of the tie (2026-12-22, source unchanged)

`RegAssign` (c2.dll 0x10bda7c0) was decoded and traced with the new `regassign_probe.py`; the tuple stream after
allocation comes from `tuple_dump.py --at update --lines`. What is now certain:

- Tuple order of the ballista block: `mov eax, unitID; mov t664, eax; imul t664; lea esi, [t664 + ecx]; push 0;
  push edi; mov tZ, targetZUnk; push tZ; mov tY, targetY; push tY; ...`. The three target loads are temporaries
  made when `push [mem]` is split; they are not colouring candidates.
- The index t664 prefers eax (the source of its copy), eax is busy, so it goes through the rotation and takes edx
  whatever state the rotation arrives in (eax and ecx are busy), and leaves the pointer at eax. tZ then skips
  eax and takes ecx. So for tZ to get edx, **ecx must be refused between the `lea` and tZ and free again at tY**:
  the only tuples there are `push 0` and `push edi`.
- The other reading, the index as a colouring candidate in edx with the rotation still at edx from the oil arm,
  does not hold up: when the index is a candidate (tests through the global unit array, as in the trebuchet arm)
  it outranks the unit ID and takes eax.

Tried on top of the agent's variants, all in the scratch folder `me_shoot` (`mk2.py`):

- last argument forms that are zero only through an earlier test (`projectileType == ET_TREBUCHET`, the same in a
  `?:`, `_offsetX & _offsetY`, `unitID == unitID ? 0 : x`): all folded before allocation, identical to the base.
  `projectileType == ET_BOILING_OIL ? 1 : 0` is not folded (three instructions more) and gives the original's
  registers, the third form that confirms the place.
- a named row offset `unitID * sizeof(Unit)`: becomes one common subexpression for the whole function, every arm
  changes (237 instructions).
- memory-memory tests on `targetY` / `targetZUnk` in front of three identical arms: the parameter becomes a
  candidate and the arms no longer merge (300 to 337 instructions).

Open: what refuses ecx to the targetZUnk temporary without an instruction. Candidates not yet examined: an entry
for that temporary in `_BvConflicts[ecx]` (`RegBuildConflict` 0x10bdb270 / `RegBuildGlobalConflict` 0x10bdba20
decide it; dump the conflict set of ecx for the block in x1 against the base), and a piece of the constant 0
that is coloured ecx but written as immediates.

## Third pass (2026-12-23, source unchanged)

- Tests on `this` as a value: equality (`(int)this == K`) lets the compiler put the constant into the arms and
  rewrites the function (263 to 284 instructions). Relational tests (`(uint)this < K`) in front of three copies
  of the call vanish cleanly (309 instructions, identical to the current code), so `this` can be kept alive up to
  the arms that way, but the target height is still loaded behind the `lea`, where `this` is dead. A volatile
  read of the height in front of the tests takes eax and keeps the tests in the code (337).
- The reading that fits everything without an invisible holder, and that the first note dismissed too early:
  **the row index of the ballista block is a colouring candidate, not a rotating temporary**. As a candidate it
  takes edx by colouring (eax holds the unit ID, ecx `this`) and consumes no rotation step; the pointer is
  still at edx from the boiling oil arm (its last temporary took ecx), so the height takes edx, the y target
  ecx (eax busy), the x target edx, exactly the original. The earlier variants that made the index a candidate
  (tests through the global unit array) gave it eax because it outranked the unit ID's piece of that block.
  Needed: the index crossing one block boundary in the ballista arm with fewer references than the unit ID
  has there (key below 20), for example one use in front of a boundary and one behind it.

## Solved in the unit compile (2026-12-23): 93.2 -> 99.7

The reading of the third pass was right. In the ballista arm the call is written six times behind five tests:
one on `DAT_UnitsState.units[unitID].uid` (the unit through the global, so the row index is computed in front of
a block boundary and is a colouring candidate) and four relational tests on `unitID` (so the unit ID's piece
has more references than the index: 70 against 73 with three tests, above it with four). The unit ID is served
first and keeps eax, the index takes edx by colouring and consumes no rotation step, the pointer is still at
edx from the boiling oil arm, and the three target loads take edx, ecx, edx. All copies and tests are removed
by the late flow passes. With five tests on the unit ID the function falls apart (289 instructions), with
three the index wins eax and the arm merges with the trebuchet arm.

## The last 0.3% (2026-12-23, not fixed)

`reccmp_report.py diff`: one entry of the mangonel switch's jump table. The original's case 4 points two bytes
behind case 1's entry (`xor eax, eax; xor edx, edx; jmp`): case 4 sets only the y offset, case 1 both. Ours
writes case 4 as a fall into case 1. Written as its own `_offsetY = 0; break;` the table is right, but the
y offset then has one reference more than the x offset (they tie at 98 in the current form), is served first
and the two swap eax / edx through the whole function (75.7%). An extra vanishing reference for the x offset
(three identical arms around one of its assignments) either changes the arm it sits in or does not merge;
the best placement (the `_offsetX = 0` of cases 2 / 6) leaves nine rows in the mangonel arm.

Also tried (2026-12-23): the balancing sweep repeated one variant at a time gives the same numbers. Case 1
falling into a y-only case 4 (`case 1: x = 0; case 4: y = 0; break;`, the original's byte layout) recolours
the whole function (300 instructions against 309); two, three, five or six unit ID tests do not recover it.
