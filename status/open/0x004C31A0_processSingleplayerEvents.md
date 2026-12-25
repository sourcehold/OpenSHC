# processSingleplayerEvents (0x004C31A0)

- Score: **90.1%**
- Source: `src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp`

## Status line

frame 0xa0 and this in ebx as in the original; the sort call stands once behind the action switch; the condition loop's head and latch are the original's (the event index gets edx, the condition index is loaded from the stack, the met flag pointer in edi and the element pointer in esi), conditions 10, 12, 13, 14 and 39 match, the action sites use immediates (kind 0.9962, delta 3, 3027 of 3028 instructions); open, 36 rows: the zero register at the invasion loop head and in the MISSION_SPECIAL loop, condition 12 hoists the player id, the year load at the event loop head, the tribeID stack slot

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 71.6 -> 71.9; delta 47 unchanged, 22 of 282 differing rows fixed, 80 bytes short)

In: the resource sums of conditions 5, 6/17 and 7 index through a local row
(`int const playerRow = currentPlayerSlotID * (sizeof(playerDataArray[0]) / sizeof(int));` and
`playerDataArray[0].currentResources[playerRow + 13] + ...`), which gives the original's `imul edx, edx, 0xe7d`
with `[edx*4 + G]` operands. Written inline per term, or through an inline helper, it folds to `imul 0x39f4`.

**Two allocation states, and the original is in neither** (traces in scratch `ag_events/color_base.txt`,
`color_a1.txt`):

- Base state: the event pointer temporary (key +192) takes ebp early, the round runs on until `savedCounter`
  (key -600) takes ebx; `this` gets edi in pieces and the zero ebx.
- "M state": the event pointer's key is -528, the round ends before `savedCounter`, `this` (-596) takes ebx in
  the next round. Prologue and frame (`sub esp, 0xa0`) are then the original's and the callee-saved registers
  agree on nearly every row, but `_eventIndex` (-833) takes edi for the whole event loop and `this` stays in ebx
  unsplit. Without the per-case `mov ebx, [esp+0x20]` reload the thirteen event-repeat tails are identical and
  are cross-jumped into one (about 2400 instructions).
- The original looks like the M state, except that `_eventIndex`, `savedCounter`, `_counter` and `_subIndex`
  never get a register (all 27 uses of `[esp+0x14]` are memory operands) and `this` is reloaded into ebx 33
  times in the action switch, which keeps the thirteen tails apart.

The base state is fragile: the month local, `keepInMemory(&savedCounter)`, or a rewrite of conditions 10 and 12
each flip it to the M state.

Ready for when the allocation is solved (exact locally at all thirteen sites, but flips the state): the repeat
date as `repeatDelay = month - repeatDelay / 12 * 12 + repeatDelay; header.month = repeatDelay;
if (repeatDelay >= 12) { header.year++; header.month = repeatDelay - 12; }` (scratch `ag_events/m1.cpp`).

Does not work: `keepInMemory(&_eventIndex)` (ratio 0.52: an escaped index stops the event pointer being cached
across calls, so the original's index is not address-taken, it lost the allocation); the year in a local for the
loop's date test (folds into the compare).

Open besides the allocation: condition 12 (the original does not thread the jump after the engineer test,
which suggests a second variable), condition 10 (`cmp ecx, 1; jle` against `cmp ecx, 2; jge`), the constants 1
and 0 in ecx across the `tl_type` dispatch.

Next: find what makes `_eventIndex` lose edi in the M state.

## volatile savedCounter on the register-month form (2026-12-24, delta 47 -> 39, raw 71.9 -> 70.1)

`int volatile savedCounter;` together with the repeat date written through `repeatDelay` (the `m1` form above):
kind 0.9653 -> 0.9680, delta 47 -> 39, frame 0x98 -> 0x9c (original 0xa0). The thirteen repeat tails stay
apart. Committed as a structural trade; the earlier source is in `status/best-raw`.

Measured on the way (unit compile, `--structural`):

- volatile `savedCounter` without the month form: delta 68.
- volatile `_eventIndex` (with or without the others): delta 620-630, imul 163 against 77: the event pointer
  is no longer cached, so the original's index is a spilled candidate, not a volatile.
- volatile `_counter` on top: delta 40; volatile `_subIndex` on top: delta 66.

Left: `this` in edi (original ebx), one stack slot short.

## volatile indexUnk instead (2026-12-24, 71.9 -> 74.4, delta 25)

`int volatile indexUnk;` on the register-month form, `savedCounter` plain again: kind 0.9734, delta 25, raw 74.4,
which beats the earlier best raw form, so `status/best-raw` is gone. Costs four extra imul (81 against 77) at
the signpost read and in the end-of-month loop (lines 2178 and 2328), where the index is now reloaded.

Second volatile on top (unit compile): `_crusaderOrArabian` delta 21, `_unitSpawnTotalAdjustment` 22,
`_repeatMonths` 22, `_scenarioEventType` 23; `savedCounter` 31, `_counter` 32; `_spawnUnitCount`,
`_amplifiedUnitTotalForUnitType`, `repeatDelay` fall into the cross-jumped state (delta 560-625).

Next: replace the volatile by what it stands for (indexUnk split in two locals, one per use site), then the
second-volatile candidates.

## No volatile: the signpost row read directly (2026-12-24, 74.4 -> 75.2)

The volatile only mattered at the invasion spawn (line 2178). Without the `indexUnk` local there (the wave's
signpost row written out in both arguments) and a separate plain index for the end-of-month loop, the state is
the same without any volatile: kind 0.9773 (was 0.9734), raw 75.2. Delta is 33 against 25, but the 25 counted
the volatile's reloads as the original's missing movs (mov 942 against 929 of 951) and had four imul too many.
The original computes the row once (`imul eax, 0x32; add eax, [signpostIndex]; shl eax, 4`, then .y and .x);
ours computes it per argument. A flat index local or a pointer local for the row falls back into the
cross-jumped state (delta 639), a volatile flat index gives 74.7.

At the same place the original keeps `_spawnUnitCount` in memory: `mov [esp+0x24], ebp` behind the division,
`mov [esp+0x24], ebx` for the clamp and `mov ebp, [esp+0x24]` behind the tribe count; ours clamps in ebp.

Volatile scan of every local on this form (unit compile, scratch `ag_events/u*.cpp`): nothing below delta 24
(`callResult`), none without new kind losses. Not a usable lever any more.

## _counter in memory through a dead address-taken use (2026-12-24, 75.2 -> 76.3, frame 0xa0)

`int _counter;` declared in the start-of-day block with `if (false) { keepInMemory(&_counter); }`: frame 0xa0 as
in the original, unit ratio 0.8505 -> 0.8595, kind 0.9777, raw 76.3.

Same trick on other locals (unit compile, scratch `ag_events/k*.cpp`):

- `_spawnUnitCount`: frame 0xa0 too and the clamp block becomes the original's (`mov [esp+N], ebx` for the
  clamp, count reloaded behind the tribe count), raw 76.0, ratio 0.8522. Together with `_counter`: ratio 0.8516,
  below `_counter` alone, so the two do not add up yet.
- `savedCounter` (alone or with others): the cross-jumped state (delta 644).
- `_subIndex`: delta 43. `_counter` + `_spawnUnitCount` + `_subIndex`: ratio 0.7723.
- `signpostIndexUnk`, `_previousScenarioEventIndex`: do not compile in that block (assigned before it).

Next: the spawn count form on top of this one (what breaks when both are in memory), then `this` in ebx.

## Entry (2026-12-24, 76.3)

Entry statement order is now the original's store order (signpost index, signpost count, previous event index).
Left at the entry: `this` and the zero are exchanged (original `this` ebx / zero edi, ours `this` edi / zero ebx),
and with it every row of the function that names them. Candidate keys at stage 4 (`ag_events/color_k4.txt`):
`this` -2735 (num 13, 98 refs), the constants num 1 -3266 and num 3 -3708. The stack slots differ too: the
original has `this` at 0x1c and the zero's variable at 0x24, ours `this` at 0xc.

### What the original does with `this` (read from the reccmp diff, action switch around line 976)

    mov eax, [esp+0x20]          ; this from its home, for the field store
    mov [eax+0x145d8], edi       ; field = 0, the zero lives in edi for the whole function
    ...
    mov ebx, eax / mov ebx, [esp+0x20]
    mov ecx, ebx                 ; this for the call, in ebx only around the call
    mov [eax+0x145d8], esi
    call sortEventsByDate

So in the original the zero is the whole-function candidate (edi) and `this` is not: it lives at [esp+0x20]
and gets short pieces (eax for stores, ebx where it must survive a call; 33 reloads into ebx, 15 of them
followed by `mov ecx, ebx`). Ours gives `this` edi for the whole function and the zero ebx. In the traces `this`
(num 13) is deferred (SOD) in the first rounds in every state and only gets a register in a late re-split
round; the difference is which register is still free then. Stage 4 keys here: `this` -2735, zero -3266,
one -3708.

Next: make the zero outrank `this` in that late round (fewer `this` references outside the event loop, or more
register uses of the zero), checking with `color_probe.py` SERVE/CPRDONE lines for num 1 and num 13.

## savedCounter in memory too: `this` in ebx (2026-12-24, 76.3 -> 81.1)

Trace of the 76.3 form (`ag_events/color_k4.txt`): `savedCounter` (key -560, legal ebx only) was served at the
end of one re-split round and took ebx; the `this` piece of the condition loop (num c2, key 3651) was only
created in the next round and found edi as its only legal register. In the M-state trace (`color_a1.txt`)
`savedCounter` is deferred early and the `this` piece (key -596) takes ebx, which is the original.

`keepInMemory(&savedCounter)` next to `_counter` gives exactly that without the cross-jumped state that
`savedCounter` alone gave before `_counter` was in memory: unit ratio 0.8595 -> 0.9204, kind 0.9824, raw 81.1,
2978 instructions against 3028. volatile `savedCounter` instead: cross-jumped (2394 instructions).
`_subIndex` in memory as well (dead address or volatile): worse (ratio 0.78-0.88).

Left: 47 mov short (904 of 951), 50 instructions short in total.

### What is left at 81.1 (unit compile side by side, `ag_events/cur5.sbs`)

Of the 50 missing instructions, 28 are `mov ebx, [esp+N]` (the `this` reload) and 5 `mov ecx, ebx`. They sit in
front of the sort calls of the action switch, for example behind the SET_WIN pointer (which takes ebx in both):

    original                              ours
    mov eax, [home]                       mov ecx, [home]
    mov [eax+0x145d8], edi                mov [ecx+0x145d8], edi
    cmp ...; je                           cmp ...; je
    mov ebx, eax / mov ebx, [home]
    mov ecx, ebx
    mov [eax+0x145d8], esi                mov [ecx+0x145d8], esi
    call sortEventsByDate                 call sortEventsByDate
    jmp tail                              jmp tail

The original starts the ebx piece of `this` in front of every such call (so it survives the call up to the loop
tail) and uses a separate eax piece for the field stores; ours passes the scratch piece to the call and reloads
ebx once behind the join. At the shared `sortEvents:` label ours has the original's `mov ebx, [home]; mov ecx,
ebx; call` already.

Without effect or worse: a `self` copy of `this` (plain or volatile) for the sort calls or for the field stores;
an own sort call at each of the 21 `goto sortEvents` sites (merged back, same 2978 instructions); arms on the
entry statements.

Next: find in c2 where a split piece gets its first block (why the call block belongs to the ebx piece in the
original): compare the pieces of `this` (id 8) in a trace of this form with the blocks of the calls.

## Agent pass on the `this` reloads (2026-12-24, 81.1, source unchanged; scratch `ag_events2`)

Fresh trace of the 81.1 form (`color_cur.txt`, `split_cur.txt`): `this` (id 8) is deferred through the early
rounds; at checkpoint 19 `BlockSplits` cuts it into four pieces: num 43 (key 2034, the SET_WIN field stores and
their sort calls) -> ecx, num 42 -> ecx, num 44 -> ebx, and num 40 (key -1064, 78 references, everything else
including every other sort-call use), which is served at checkpoint 27 with ebx as its only legal register. So
in ours the sort calls sit inside one big ebx piece and no split point lies between a case body and its call.

The original's listing needs the opposite: the reload is mid-block, directly in front of the call's
`mov ecx, this` (004c4361-4371, 004c4382-438d: `call X; mov ebx, [home]; mov ecx, ebx; call sort`, no label in
between), and the case bodies are outside the ebx piece (the lion loop keeps the constant 1 in ebx:
`lea ebx, [esi+1]` at 004c4e84). So the big piece did not exist as one piece when the case-local values were
coloured.

c2 side (read in Ghidra): `InsertAdditionalSplits` (0x10b15d50) groups blocks into classes by free registers
and puts split points on class boundaries; only `BlockSplits` (0x10b16360) puts a split in front of a use
mid-block, when the running free set is empty there. In ours the sort-call blocks reference only
eax/ecx/edx, so they join the dispatch's class. Which path gives the original's mid-block split is open
(`InitialSplitPoints` 0x10b0ded0 in a late round was not checked).

No gain: a `self` copy with a dead address-taking or volatile, for all uses or only in the event loop (the
cross-jumped state, 2460-2540 instructions); `continue` for `break` behind a sort call (same code).
False lead: 33 `ColMakeSplitPointOne` calls at checkpoint 35 come from `ForceNoAirlocks` at one block head,
not from the sort calls.

Next: make something else hold ebx inside the action switch before checkpoint 27 (first candidate: the lion
loop's constant 1), so piece num 40 is deferred and cut again; check with `ag_events2/split_probe.py` for
`BSP ... id=8` or `MSP1` lines at the sort-call blocks.

### Lion loop constant (2026-12-24, no gain)

The original keeps the constant 1 in ebx in the lion loop (`lea ebx, [esi+1]`, `add esi, ebx`,
`mov word [..], bx`); ours has immediates. Two or three vanishing arms on `valueUnk++` and on the two tribe
stores (test variables `newTribeID`, `valueUnk`, `spawnX`; scratch `ag_events/as1`, `as2`): same code or worse.
An opaque local in place of the 1 (to see whether an ebx holder there cuts `this` per case): it does not take
ebx and the 28 reloads stay missing (`ag_events/L1.cpp`).

`p4/callcount.py` on the current build: no merged call left in this function (or in any open game function).

### Correction: the frame of the 81.1 form is 0xa4 (2026-12-24)

The build has `add esp, 0xa4` (original 0xa0); the "frame 0xa0" above held only for the 76.3 form. Stack
elements of the current form (`slot_probe.py`, scratch `ag_events/slots.txt`): 17 four-byte elements in 14
colours plus the three arrays. `savedCounter`, `_counter`, `spawnX` and `spawnY` are address-taken and cannot
share a colour; the original has 13, so there one of the two counters is in memory without its address taken
and shares a slot. No form found: `savedCounter` alone with a dead address-taking, `_counter` volatile next to
it, `savedCounter` volatile next to `_counter`: all the cross-jumped state (2390-2394 instructions); both in
one two-element array: 0xa4 again.

### A memory-homed copy of `this` for the sort calls (2026-12-24, no gain; scratch `ag_events/sf*.cpp`, `sg*.cpp`)

`MapPropertiesState* self = this;` with a dead address-taking, used only for the 33 sort calls: each call now
loads the pointer from its home in front of the call, as the original does (14 of the 28 missing reloads
appear), but into ecx (`mov ecx, [home]; call`), where the original loads ebx and copies it (`mov ebx, [home];
mov ecx, ebx`), i.e. the reloaded value is the one the loop goes on with. Unit ratio 0.8922 against 0.9204,
delta 54 both. With the field stores through `self` too: delta 50, ratio 0.8879; only the field stores:
delta 43, ratio 0.9109. With the loop's latch test through `self` as well: lower again (0.8795). A memory
barrier in front of each sort call does nothing useful here (the calls merge, delta 102).

## Symbol padding at the function top: no effect (2026-12-24)

1 to 40, 64, 128, 256, 512, 720 and 1024 dead zero-initialised locals at the top of the function (unit
compile): same code at every count, or slightly worse at the large counts. Declaring single locals zeroed at
the top (`hoistsweep.sh`) or adding a zero initialiser to one declaration (`initsweep.sh`) found nothing
beyond what is committed.

## The `this` reloads come from one shared re-sort block (2026-12-24, 81.1 -> 81.3, delta 54 -> 29; scratch `ag_events3`)

The 28 missing `mov ebx, [home]` are not an allocator split in front of each call. The original has one shared
re-sort block that the event cases jump to; c2 copies that block into every predecessor that reaches it by an
unconditional jump, and each copy carries the reload the block's head has (`mov ebx, [home]; mov ecx, ebx;
call`). Conditional jumps keep targeting the surviving copy. Evidence in the original: `quick_diff --targets`
shows all 13 `jl` of the event-repeat tails landing on one instruction, the `mov ebx, [home]` of the first
repeat site.

Committed (`best_goto.cpp`): 24 of the 32 own `this->sortEventsByDate(); break;` sites are `goto sortEvents;`
(20 single sites plus the four SET_WIN arms, which keep their field store and share one goto behind the chain).
Unit ratio 0.9282, kind 0.9869, delta 29, 3005 of 3028 instructions, mov 930 of 951, 116 differing rows
(was 145), 6 reloads still missing. Seven sites keep their own call; each made the row count worse when
converted on top.

Not committed (`best_break.cpp`, raw 80.7, norm 76.6): the sort call once behind the inner switch, every own
site a plain `break;`, the 21 conditional gotos kept. Delta 21, 3027 instructions, mov 944, no reload missing,
but 144 rows: the constants 0 and 1 keep edx / ecx from the end of the condition loop into the case heads
(`cmp [G], edx`, `mov [G], ecx` against immediates), and SET_LOSE_AND_MESSAGE no longer merges its month tail
into SET_WIN_AND_MESSAGE (an 11-instruction copy; nine break / goto combinations in the two
`if (scratchUnk >= 12)` blocks give identical code). This is the natural source form and the direction to
continue from once those two are solved.

c2 side: `InsertAdditionalSplits` is called from `UpdateAffectedGlobregs` (0x10b15470) right after a colouring
takes the last legal register of other candidates (here the event-pointer temporary taking ebp; 58 candidates
cut, 12 regions). Sort-call blocks reference only eax/ecx/edx, so no region border falls at a call. Block +0x54
includes live-through registers. `InsertSplitPoints` (0x10b13460) runs per candidate being coloured and gives
the `mov ecx, [home]` inside the SET_WIN search loop, as in the original.

Still open:

- survivor of the repeat tail: our 12 `jl` land on the last repeat site, the original's on the first. An
  explicit shared label (`repeatEvent:` at the first site) falls into the cross-jumped state (2378-2384);
- frame 0xa4 against 0xa0; conditions 10 and 12; the 1 / 0 in ecx at the `tl_type` dispatch (73 differing rows
  before the action switch).

No gain: three arms around a sort call or the statement before it (tests on `valueUnk`, `_eventIndex`,
`(int)this`: 2977-2989, no reload; on `scratchUnk`: kind 0.963); opaque `one` in the lion loop (2980, delta 52);
named event pointer used behind the switch (2985); all conditional gotos as `break` (216 rows); all sites as
goto (3027 instructions, 157 rows); other dead address-taking sets on this form (126-255 rows).

## Sort call once behind the switch, frame 0xa0, conditions 10 / 12 / 39 (2026-12-24, 81.3 -> 84.7; scratch `ag_events4`)

Unit numbers: ratio 0.9282 -> 0.9391 (with stack offsets 0.9034 -> 0.9344), kind 0.9907, delta 29 -> 20,
3012 of 3028 instructions, frame 0xa0, differing rows (`--sbs -s`) 194 -> 82, branches landing elsewhere
34 -> 14. `ag_events4/buildbb.py OUT 7 4 1` rebuilds the form from `ag_events3/best_break.cpp`.

Action switch (the `best_break` form now wins):

- SET_LOSE_AND_MESSAGE: three identical arms (tests on `valueUnk`) around its `header.month = scratchUnk`
  store. The tail then jumps into SET_WIN_AND_MESSAGE's month step with the year in eax, as in the original.
  A source `goto` into the WIN tail made the wrong arm keep the block.
- The constants 0 / 1 no longer run from the condition loop into the case heads (same arms); the latch
  `add eax, 1`, the post-loop `cmp ..., 0` and the `tl_type` dispatch are the original's.
- No repeat site is left in the `--targets` list.

Frame: the extra colour was the invasion loop's `eventIndex*57 + 0x171` temporary (weight 2). In the original
it shares 0x18 with the condition loop's `eventIndex*57`; ours could not join because `_spawnUnitCount` had
that colour and the two address-taken counters blocked all others. `_counter` and `savedCounter` with their
dead address-taking are now declared inside a `case 3: { ... }` scope, so they interfere only there,
`_spawnUnitCount` joins `_counter`'s colour and there are 13 colours. Slot order by weights with vanishing
arms on global tests: `_counter = 0` in 3 arms, `_subIndex = 0` hoisted out of the for-init in 7 arms
(condition loop) and 4 arms (invasion loop), case 21's value load plus its `if` in 3 arms; every reduction
loses 48 to 87 rows.

Conditions:

- 12 exact: no `eventUnitType` local, the unit type read from the field in every test;
- 10 exact: a plain `for` over `units[i]` with field reads; explicit `if (maxUnitCount <= 1) goto conditionMet;`
  in front of both loops;
- `conditionMet:` sits in case 19's then-arm (the original's shared copy is there);
- case 39 exact: `conditions[_subIndex]` and `if (Section1080 > 0) break; goto conditionMet;`;
- case 8: `goto searchOpenInvasion` puts the met copy first (one row left, `lea ecx, [edx+1]` / `add ecx, 1`).

The met code (`savedCounter++; *p = 1`) behaves like the sort block: c2 copies a block reached by an
unconditional jump into each predecessor after register allocation.

Still open:

1. `eventIndex*57` and `_subIndex` are loaded from the stack at every use in the original; ours keep them in
   edx / eax from the loop head (about 60 lines of ecx / edx swaps in the resource sums and most of about 130
   displacement-only lines in the reccmp diff);
2. pConditionIsMet in esi and the element pointer in edi, the original the other way round (about 30 lines);
   all met pairs as `goto conditionMet` is the natural form but tips the allocation;
3. condition 12 hoists the player id into ebx (two extra `this` reloads);
4. the post-loop 1 in edx (original eax) at 6 action sites; cases 13 / 14; year in ecx at the event loop head;
   the invasion loop's `_subIndex` in ecx; zero registers in the MISSION_SPECIAL loop and case 1 head;
5. slots: spawnX / spawnY exchanged (tie 5 / 5), `tribeID` at 0x18 (original 0x24), one store at 0x2c.

No gain: a year local or field / local combinations for the date test (identical); `_subIndex` with dead
address-taking (254-258 rows); literal `conditionIsTrue[13]` / `[14]` (111-219); met block once behind the
condition switch (394-402) or all pairs as goto (640, frame 0x9c); per-site `goto conditionMet` for the other
26 pairs (12 neutral singly, together `this` moves to edi, 229); a named `conditionRow` (87, memory-homed 336);
130 single arm places (only the LOSE month store gains); spawnX / spawnY declaration swap (nothing).

## Conditions 13 / 14 through a one-pass loop, slots (2026-12-24, 84.7 -> 85.1; scratch `ag_events5`)

Ratio 0.9391 -> 0.9427, kind 0.9936, delta 20 -> 7, 3025 of 3028 instructions, differing rows 82 -> 55.
Notes for the next pass: `ag_events5/findings.txt`.

1. **Cases 13 / 14.** The original has `eventIndex*40 + 0x2df4` as a value of its own, computed in the loop
   head (`lea ecx, [eax*8 + 0x2df4]`), kept in ecx and used as `mov [ebx + ecx*4 + 0x34], eax`. That only
   appears when the store's index is a loop variable that becomes constant late:
   `for (int condition = 13; condition <= 13; condition++) { ...conditionIsTrue[condition] = 1; }`.
   With `[_subIndex]` the store merged into the pointer; a literal index folds to 0xb804.
2. The sub type of conditions 13 / 14 (in `al`) must be served before the row value (key 104 against 124-228):
   four identical arms around the sub type load (three do nothing). Cases 13 / 14 are then exact, including
   the stack reloads of `eventIndex*57`.
3. Three arms (tests on `valueUnk`) around `header.year = 1181` in SET_TURN_OFF_REPEATING_INVASIONS take the
   constant 0 out of the registers behind the condition loop (costs two rows there).
4. Slots: a test on `spawnY` in the arms around `valueUnk = 0` of SET_LION_ATTACK (weight 6) and three arms
   around the `crusaderArabian` load of the spawn loop (event pointer home, weight 8): event pointer home,
   spawnY and spawnX as in the original. `tribeID` at 0x18 and the store at 0x2c unchanged.
5. The `_subIndex = 0` chain of the condition loop needs 3 arms, not 7; the case 21 arms are gone.

`default: break;` on the condition switch and six other switches: identical code. The stack reloads in cases
13 / 14 came from the row value taking ecx, not from a region cut.

Still open:

- loop head (about 9 rows): the `_subIndex` head piece (key 216, only edx legal) is served before the
  `eventIndex` piece (key 140); the original gives edx to `eventIndex` (`lea ecx, [edx + 1]` in case 8) and
  `_subIndex` gets nothing, hence its per-use loads;
- pConditionIsMet (key 820) esi / element pointer (280) edi: five met sites as goto give the original's
  registers but the constant 0 takes edi over the whole event loop (153 rows); four sites are code-neutral;
- constant 1 in esi from the loop latch to the action sites (about 10 rows);
- condition 12's hoist into ebx, the year load at the event loop head, the invasion loop head
  (`_unitSpawnTotalAdjustment` takes ebp although ecx is legal), MISSION_SPECIAL zero registers, case 8 `lea`.

No gain: literal `[13]` / `[14]`, helper with constant argument, cast index, row pointer / struct locals;
`_subIndex` with dead address-taking (287 rows), volatile (404), one-element array (scalar-replaced); all met
pairs as goto (310-375); arms around the pointer assignment, `*p = 0` or `_counter++` (66-139); year in a
local with a barrier (148); arms on `this` fields in condition 12's loop (128); tests on `_subIndex` in front
of the loops (invasion head exact but a dead load remains); about 2000 single 3-arm variants.

## Loop head, latch and action-site constants (2026-12-25, 85.1 -> 90.1; scratch `ag_events6`)

Ratio 0.9427 -> 0.9668, kind 0.9962, delta 3 (add 317/316, jmp 113/112, lea 78/79), 3027 of 3028
instructions, frame 0xa0, differing rows 55 -> 36, 6 branches landing elsewhere. Notes: `ag_events6/findings.txt`.

Audit of the variable model (asked for after giveTribeAnInstruction): the two `keepInMemory` hacks stay.
The original's only `lea reg, [esp+N]` rows are spawnX / spawnY; `_eventIndex` and `_subIndex` are not escaped
(the event pointer and the element pointer survive calls). All four counters are plain candidates that lost
the allocation. Without the hacks the best form is `ag_events6/N6.cpp` (53 rows, 0.9599, needs three met
sites as `goto conditionMet`): `savedCounter` as a whole candidate has key -540 and is served just before the
round ends at the invasion loop's `_subIndex` piece (-568), taking ebp from the event pointer; each met site
as a goto lowers its key by about 60. `_counter`, `tribeID` and `_spawnUnitCount` then share slot 0x24 as in
the original, but the slot order is wrong (group 16, `this` 14, `_subIndex` 13; original `_subIndex`, `this`,
group), about 17 rows.

Solved:

1. **Condition loop head and case 8 `lea ecx, [edx+1]` exact.** In the round that splits the deferred
   candidates `_subIndex` (benefit -212) was handled before `_eventIndex` (-228) and took edx in the block
   behind the enabled test; the original gives edx to `_eventIndex` and `_subIndex` gets nothing (its three
   loads and `cmp [esp+0x1c], 0x27`). Three identical arms around `_counter++` behind `_eventIndex == K` tests
   are the extra references; tests and arms vanish. All seven registers are busy in that block, and edx goes
   to whichever of the two is split first.
2. **Latch exact; pConditionIsMet in edi, element pointer in esi**: `goto nextCondition` in place of
   `continue` for the enabled test. The constant 1 no longer holds esi from the latch.
3. **Constant 1 behind the condition loop in eax, immediates at the six action sites**: two identical arms
   (`valueUnk > K`) around the pair `header.done = 1; scenarioEventTimers[valueUnk] = 1`.
4. **Invasion loop head** loads `_subIndex` from the stack: `_subIndex = 0` at the start of case 1, ahead of
   `isInvasionImminent = 0`.
5. Removed, same or better code without: arms on `_counter = 0`, on both `_subIndex = 0` inits (the condition
   loop is a plain `for`), the SET_LOSE_AND_MESSAGE month arms, the 1181 arms, one `crusaderArabian` arm.

Still open (36 rows):

- invasion head (about 12): the zero for `isInvasionImminent` and `_subIndex` is in eax and stored early; the
  original keeps it in esi and stores `_subIndex` at the loop; `eventIndex*57` order, one load register;
- MISSION_SPECIAL zero registers (7); condition 12's player id hoisted into ebx (3); year load at the event
  loop head (2); `tribeID` slot 0x1c against 0x24 (3);
- one `add [ebp+0x5b4], 1` order, one `mov ecx, esi`, one event-pointer reload register; two `G` / `G+G` rows.

No gain: all 25 met pairs as goto (339-358 rows); hill climbs over the goto sites on four bases (53 without
the hacks); `_eventIndex` tests on other statements of the block or in the 13 / 14 sub-type chains (tests
stay, 3038-3063); more arms on the case 8 init (51-69); a zero local for case 1 (identical); fourteen
spellings of the year test (one gives the load but `jg` for `jl`); about 530 single three-arm places with
three test variables on the 87.7 form.
