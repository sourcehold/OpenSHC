# pathPlanningForTribe (0x004A79A0)

- Score: **81.4%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp`

## Status line

The original keeps the doubled start tile (tile*2, the index into the 16-bit layers) in a stack slot of its own for the first CertainPathLayer store and both BuildingLayer reads (frame 0x18, ours 0x14); in ours it exists up to the regalloc IL and is folded back into [reg*2] inside GlobalRegAlloc (FoldTooCheapDefs); vanishing tests found by the sweep bring the registers closer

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

## Ring loops (2026-12-24)

In both ring loops the original computes `lea eax, [esi + idx*4 + tilesQueue]` and overwrites it at once with
`mov eax, ecx` (a copy of the tile loaded into ecx for the height read): the address of the queue element is
left behind by a later read of the same element that CSE turned into a copy. Writing
`this->searchQueue.tilesQueue[this->searchQueue.readIndex]` at every use (no `_tile` local) gives exactly that
(327 instructions, delta 8 -> 4); `int const& _tile` gives the lea but reloads through it.

Still open:
- the doubled start tile in its own slot (see the status line). A byte offset variable
  (`*(short*)((char*)Layer + offset)`) with a dead address-taking gets its own slot but grows the frame by 4
  and the `y` arms stop merging; a dead address-taking of `_startTile` alone changes nothing.
- an extra `jmp` at the entry of both ring loops: ours loads the start tile into ecx in front of the loop and
  jumps past the reload at the loop top; the original loads it inside the loop only.
