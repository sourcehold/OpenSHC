# predictUnitInterceptPosition (0x00521500)

- Score: **96.3%**
- Source: `src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp`
- Best raw score kept in `status/best-raw/0x00521500_predictUnitInterceptPosition.cpp` (see its header and README.md there)

## Status line

Reimplemented (counted: 88.3 since the unit's tribe ID is an int local read after the target speed, the original's single movsx load; size-exact: 544 bytes as the original (was 546), 162/162 instructions, delta 1 -> 0, kind 0.9908 -> 0.9753; the 96.3% source is kept in status/best-raw); left: the tribe ID and the target speed swap esi and edx, which moves the later loads with them (auto search toward unitTribeID=esi,targetSpeed=edx: nothing)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    33 jg       ->    35 add ecx, ecx                       ours    33 ->    35 movsx edx, word ptr [eax + G]      src 32
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22, source unchanged: nothing ranks above the base)

The base is at delta 0, 162 of 162 instructions; what differs is an esi / edx swap. The original holds
targetSpeed / targetFactor in edx and the unit's tribe ID in esi; ours the other way round, and the later loads
follow.

Cause (`color_probe.py --uses`, `--spill`): `unitTribeID` has key 44 and is served in round one, taking edx;
`targetSpeed` has 28 and takes esi. The 44 is 12 for the definition, -4 for crossing the two `?:` arms, +36 in
the block after the join: three references x 2 x six candidates, because `imul esi, esi, 0x334` is done in place
on the candidate and the address use counts as well. In the short-local form the conversion makes the imul
operand a block-local temporary, the candidate has one use and key 20, and every register matches, at the cost
of one `movsx esi, si` (scratch `ag_intercept/v30.cpp`: ratio 0.9969, one hunk, 163 instructions).

Missing: a conversion between the `int` tribe ID and the multiply that emits no instruction but survives as a
separate tuple until Spillcosts.

Tried: a named target tribe ID in three orders; the tribe ID load in both arms of the speed test (key 48);
`unsigned`, pointer arithmetic, 64-bit index (identical or worse); `*= 4` folded into the `?:`; max-macro forms;
one variable for speed and factor; the tribe ID in a reused parameter. Moving the candidate to round two alone
does not change its pick.

## Key lever tried (2026-12-23, source unchanged; scratch folder `me_pred`)

`targetFactor *= 4;` in three identical arms, placed behind the unit speed read (`u1.cpp`), serves the target
factor before the unit's tribe ID: every register is then the original's (unit ratio 0.9877 against 0.8827).
But the first of the two tests survives (`cmp [global], 12345; je`), 164 instructions against 162, with three
different pairs of test globals. Not taken: two instructions too many. Larger arm bodies (the unit step with
it) lose the registers again; tests on the factor itself are folded into the arms.

Open: why the first test survives here when it vanishes in UpdateKillingPit and UpdateMaceman. The arm body
here redefines a value that is spilled right behind it (`add edx, edx; add edx, edx; mov [slot], edx`).

Added 2026-12-23: the surviving test comes from the spill store. With `targetFactor *= 4` in the arms each arm
is `add; add; mov [slot], edx`; the store is hoisted in front of the branch as the common head of the arms,
which happens after the pass that would remove the then empty test. Splitting the scaling so that the arms
hold no store (`targetFactor *= 2` in the arms, `*= 2` behind them, `z1.cpp`) removes both tests and keeps the
count at 162 with the original's registers for the factor and the tribe ID, but the two doublings come out as
`lea ecx, [edx + edx]; lea edx, [ecx + ecx]` and the unit speed moves to esi (unit ratio 0.969 against 0.883,
two `add` fewer and two `lea` more). Not taken while the structure is exact in the current form.

## Serve order of the tribe ID and the target speed (2026-12-23, source unchanged; scratch folder `pred`)

`color_probe.py` (stage 4) on the committed form: unitTribeID key 0x44 (c24 = 4), targetSpeed key 0x28
(c24 = 3), targetFactor key 0x20. The tribe ID is served first and takes edx, the target speed then gets
esi. The original has them the other way round, so there the tribe ID's key is below the target speed's.

- best-raw form (`short` tribe ID declared in front of the target speed): tribe ID key 0x20 (c24 = 2),
  the original's registers everywhere, but the 16-bit candidate is loaded `movzx` and extended again at the
  index (163 instructions). `ushort`, a non-const `short`, a `(ushort)` cast at the index or a struct member
  keep the second extension; any `int` / `uint` typed form (also `int x = (ushort)field`, a bit-field, a
  struct with an int member) has the high key again.
- three vanishing arms on the tribe ID around one of the later `targetFactor /= 2` statements: key 0x11,
  the original's registers (8 differing rows against 24), but the tribe ID then lives past its `imul` and
  is copied (`push ebx; mov ebx, esi`, 163 instructions).
- arms between the tribe ID's definition and its use (around the ternary or `targetFactor *= 4`, tests on
  `(int)this`, the unit IDs or the target speed): one test survives (164 to 174 instructions).
- no effect: the declaration order of `targetFactor` / `unitStep` / `targetX` / `targetY` against the tribe
  ID (declared first as plain `int`), a second read of the tribe's speed, the tribe as a pointer local, the
  order of the four speed statements, 64 symbol-count shifts (`real_shift_sweep.py`, one code for all).
- three arms on `(int)this` around a later `targetFactor /= 2`: kind 0.9938 (the `push ebx` moves to its
  place) but `this` then holds ecx and the unit speed moves to edx.

Needed: an `int` tribe ID whose key is below 0x28 without a use behind the `imul`, or a target speed with a
key above 0x44.
