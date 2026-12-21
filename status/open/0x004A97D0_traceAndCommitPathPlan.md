# traceAndCommitPathPlan (0x004A97D0)

- Score: **64.2%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp`

## Status line

curY volatile (the original reads it from its stack slot at every use) and isClimbable declared first give the original's curY slot and isClimbable in ebp; left: the original keeps the constants 0x100 and 1 in edi (re-set at the loop head, entered by a jmp) where ours uses immediates, so the building temp takes edi instead of eax; reusing the parameters explicitly for curY, next, distance and isWalkableArea measured equal or worse

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
