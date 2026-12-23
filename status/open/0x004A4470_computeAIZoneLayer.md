# computeAIZoneLayer (0x004A4470)

- Score: **97.8%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp`

## Status line

instructions and slots equal; left: in the first pass y and the tile swap ebp and ebx (each has one legal register in ours, the other one in the original), and one add is issued two instructions later

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/computeAIZoneLayer.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23; scratch folder `me_zone`)

88.8 -> 97.8. The original tests the path connection of the neighbour as an int in a register
(`movsx ecx, word [..]; test ecx, ecx`) where every plain spelling folds into `cmp word [..], 0` (an int local,
`!x`, a one-case switch, casts). With the value in ecx the direction counter takes edx and every temporary of
the pass follows. What keeps it in a register: an int local, the zero test, and then two more tests on the
local in front of three identical copies of the linkage block that follows. The copies are merged and the two
tests deleted by the late flow passes; 258 of 258 instructions.

Left: y and the tile of the first pass sit in ebx / ebp where the original has ebp / ebx. `color_probe.py`:
the tile is served first with ebp as its only legal register, y next with only ebx. Declaration order does not
change it. (`test cl, [mem]` against `test [mem], cl` in the unit diff is the listing's spelling of the same
instruction.)
