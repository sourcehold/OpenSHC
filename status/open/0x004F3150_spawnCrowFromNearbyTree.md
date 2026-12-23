# spawnCrowFromNearbyTree (0x004F3150)

- Score: **98.3%**
- Source: `src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp`

## Status line

Register allocation of two loads

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/LandscapeState/spawnCrowFromNearbyTree.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_crow`)

Six rows, all registers; slots and branch targets are equal. `regassign_probe.py`: ours gives the matrix index
(`lea r, [edx + eax*8]`) eax by rotation and the neighbour tile load behind it edx; the original has the tile
load in eax as well, and the owner load at line 43 in ecx where ours has eax. That is one rotation step fewer
in the original: its index is not a rotating temporary there (a copy of y that keeps y's register by
preference would behave so). No effect: the index, the matrix value or the neighbour tile as named locals
(all forwarded), the row read from the unit field, a second variable for the row. `short` for y costs an
instruction.

Added 2026-12-23: the direction counter still alive at the tile load would explain the original (eax taken
again because ecx and edx are busy). Tests on the direction in front of three arms holding the next plain
statement keep it alive far too long (the whole colouring changes, 90 rows); a copy of the tree ID in three
arms right behind the load is folded away.

Added 2026-12-23 (sweep): three identical arms behind two tests on y, direction, treeID, unitID or playerID
around each one-line statement of the function (`playerID = ...`, `targetX = 0`, `targetY = 0`,
`closestDistance = 10000`, `closestDistance = distance`, `playedSound = TRUE`): nothing below the current six
rows (best: playerID around `playedSound = TRUE`, six rows again). Scratch tool: `armsweep.sh` / `armsweep.py`.
