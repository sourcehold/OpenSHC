# aiRecruitUnits (0x004D3AE0)

- Score: **61.4%**
- Source: `src/OpenSHC/AI/AICState/aiRecruitUnits.cpp`

## Status line

unitType is set at the top (the zero holds ebx up to the loop, as in the original), recruitCount++ for the second test, behaviourType has no initial value (the original stores none), and the AIC element's address is a named pointer with a memory home (the original stores it once at [esp+0x14] and reloads it at each use); kind 0.9619. Left: the original holds the constant 8 in edx in the loop where ours holds the zero, the frame is 0x14 (ours 0x18: playerID is loaded into its register after i is stored), this and playerID swap ebp / edi; 17 bytes short

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AICState/aiRecruitUnits.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AICState/aiRecruitUnits.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AICState/aiRecruitUnits.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 50.8 -> 61.4; kind 0.9218 -> 0.9619, delta 9 confined to cmp / test / xor; 303 instructions against 300)

The new lever: **the CSE'd address `&this->aics[aicIndex]` as a named pointer with a memory home**
(`AICSpecification* aic = ...;` in front of the moat test, plus the dead `keepInMemory(&aic)`). The original
stores that address once (0x4D3C38, `[esp+0x14]`) and reloads it into a scratch register at each use. As a
compiler temporary it took a callee-saved register in the loop, which is why "unitType at the top" used to lose
(326 instructions without the pointer). With it, `this` and `playerID` each hold a callee-saved register through
the loop and the two `DefDiggingUnit` arms match.

Which accesses go through the pointer matters: the loop's (`DefDiggingUnit` twice, `DefWalls`,
`tradeAmountEquipment` twice) do, the two `DefDiggingUnitMax` tests stay `this->aics[aicIndex]`. With those two
through `aic` as well the pointer becomes a copy of the index register, takes edi in round one and cuts `this`
into three pieces (best raw in the unit compile, 0.8383, but delta 12; scratch `ag_recruit/bestraw.cpp`).

Also in: `unitType = UT_NONE` right after the `aiType` read (`xor ebx, ebx; cmp eax, ebx`, the zero in ebx up
to the loop), `recruitCount++` for the second `!= 0` test (no duplicated `neg` / `sbb`), `behaviourType` without
an initial value (the original stores no 0 and reuses the `this` slot; it is assigned in the attacking arm of
the iteration that uses it).

Lowest delta seen: 3, at ratio 0.66 and kind 0.9353 (scratch `ag_recruit/d.cpp`); not taken, its differences
are instruction kinds where this form's are a constant in a register.

## Still open (after this pass)

1. In the loop ours holds the zero in edx (`xor edx, edx` three times, compares and stores with it); the
   original holds the constant 8 there (`mov edx, 8` at the loop top) and uses `test` and immediate zeros. It
   also loads `aicIndex * 0xa9` into ecx at the loop top, ours per arm.
2. Frame 0x18 against 0x14: the original loads `playerID` into ebp at 0x4D3C26, in front of the moat call, so
   the parameter's slot is free for `i`; ours loads it at the loop preheader, after `i = 0` is stored.
3. `this` and `playerID` swap ebp / edi in the loop (register swap).
4. `mov ecx, edx ... call ... mov edx, ecx` around `getCurrentDesiredAttackRaidUnitCount` (0x4D3BFE): the
   original relies on the callee leaving ecx alone; ours reloads `this` from the stack.

Tried on top: volatile `aic` (kind 0.8179); seven spellings of the pointer expression (identical); dead
address-taking of `behaviourType`, `i`, `playerID` (no gain, or the player offset recomputed after every call);
the parameter reused as the loop counter (the offset recomputed three times).
