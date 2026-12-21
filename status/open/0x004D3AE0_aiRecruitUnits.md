# aiRecruitUnits (0x004D3AE0)

- Score: **50.8%**
- Source: `src/OpenSHC/AI/AICState/aiRecruitUnits.cpp`

## Status line

the original keeps 0 in ebx from entry until unitType takes it: declaring unitType at function level gives that, but this then loses edi and i takes ebp instead of the dead playerID slot (quick_diff 0.696 -> 0.670, 301 -> 324 instructions); recruitCount++ (0.673) and an uninitialised behaviourType (the original stores no 0 for it, 0.685) also lower; the raid callee in the same unit (tu_merge) changes nothing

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
