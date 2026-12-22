# processSingleplayerEvents (0x004C31A0)

- Score: **71.9%**
- Source: `src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp`

## Status line

condition loop: local_a0 takes ebx and this moves to edx where the original keeps this in ebx and local_a0 on the stack; resource sums of conditions 5/6/7 use imul 0x39f4 where the original uses imul 0xe7d with [r*4]; case 8's met block is cross-jumped; event repeat blocks subtract 12 from the month in memory where the original keeps it in a register; the resource sums of conditions 5, 6/17 and 7 index through a row local (imul by 0xe7d and [r*4] operands, as in the original)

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
