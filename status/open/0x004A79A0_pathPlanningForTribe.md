# pathPlanningForTribe (0x004A79A0)

- Score: **81.1%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp`

## Status line

The original keeps the doubled start tile (tile*2, the index into the 16-bit layers) in a stack slot of its own for the first CertainPathLayer store and both BuildingLayer reads (frame 0x18, ours 0x14); in ours it exists up to the regalloc IL and is folded back into [reg*2] inside GlobalRegAlloc (FoldTooCheapDefs); an explicit doubled local, re-reads through the queue, no local at all, volatile and an inline height helper measured, shift_sweep flat over 0-63; vanishing tests found by the sweep (81.1)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
