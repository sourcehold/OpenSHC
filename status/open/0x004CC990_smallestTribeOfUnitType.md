# smallestTribeOfUnitType (0x004CC990)

- Score: **96.2%**
- Source: `src/OpenSHC/AI/AICState/smallestTribeOfUnitType.cpp`

## Status line

Init store before guard

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AICState/smallestTribeOfUnitType.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AICState/smallestTribeOfUnitType.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AICState/smallestTribeOfUnitType.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_small`)

Two items: the tribe ID's zero store sits between the guard's `cmp` and `jne` in ours and behind the guard in
the original (with the other two initial stores), and the size read in the loop is in eax in the original, ecx
in ours.

The original reads `xor esi, esi; cmp edx, esi; jne` with esi the loop index, so `i = 0` comes in front of
the guard and the tribe ID's store behind it. Written that way (index declared first, the tribe ID behind the
guard in four positions) the colouring changes: the index takes edi, the player ID esi, the count is spilled
(67 rows, kinds 0.893). The tribe ID's declaration alone moved behind the guard, or initialised a second time
there (the first store is then dead and goes): the guard compares with a zero in eax shared with the return
value and the function shrinks to 98 to 101 instructions. `return smallestTribeID;` or a compare with the
variable in the guard: no change.

Sweep (`armsweep.sh`): two vanishing tests on i, count, tribeID, playerID, unitType, offset or aicIndex around
each one-line statement: nothing below the current five rows.
