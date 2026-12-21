# recruitHarrassingSiegeEngines (0x004CD2A0)

- Score: **85.0%**
- Source: `src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp`

## Status line

the original stores the tribe ID and UID before addUnitToTribe; written that way (also with the UID read into a local first) tribeID and unitID swap edi/ebx through the function, which scores lower

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    69 je       ->    75 mov ecx, edi                       ours    69 ->    75 push edi                           src 99
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
