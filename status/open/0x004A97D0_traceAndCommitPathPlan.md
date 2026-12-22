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

## Agent pass (2026-12-22, source unchanged)

Root cause, from `color_probe.py` and `reg_scores.py --whycost`:

1. `building` (the building at the next tile, key 80, two references) is a first-round candidate and takes
   **edi**: its legal set is eax, ebx, ebp, edi, and eax costs 1 (`PREF +1 by isWalkableArea`, which is a copy
   of `logic`, coloured eax).
2. With edi gone, the constant 0x100 is legal only in ebp, `isClimbable` takes ebp, and 0x100 never gets a
   register. The original has `building` in **eax** and 0x100 in edi (`mov edi, 0x100; and eax, edi`, both
   `test [n*4+logic], edi`, and a reload block on the loop's back edge).
3. The `cmp word [n], di` / `cmp [isWalkableArea], edi` of ours are a late rewrite onto a register known to be
   zero; at allocation time they compare with the constant 0 whatever the source says.

One structural trade, not taken (raw lower, delta equal): in the `param_5 == 3` branch,
`BuildingLayer[n] != 0` for `!= building`. It gives the original's whole 0x100 handling and the sixth `jmp`,
but the `building` load folds into the compare (three instructions of another kind) and `dir` / `n` swap
ecx / edx (ratio 0.7536 against 0.8107, kind 0.9614 against 0.9563, delta 4 both).

Tried without effect: every declaration position and spelling of `building`, `n`, `logic` and
`isWalkableArea`; `short building` (worse); volatile reads (extra instructions); `curY` with a dead
address-taking in place of volatile (dropped by the compiler, `curY` takes ebp); `pathPlanIndex++` in both arms.

Next: a form that keeps `building` a two-reference candidate and gives it eax in the first round (an eax
affinity of its own, or an edi charge that `high` and `d` do not see). The constant 1 in edi
(`mov edi, 1; add ecx, edi`) then needs its three-use piece to have a benefit above 0.
