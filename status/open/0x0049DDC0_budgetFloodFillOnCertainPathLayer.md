# budgetFloodFillOnCertainPathLayer (0x0049DDC0)

- Score: **94.5%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp`

## Status line

Two stack slots exchanged: the original has the current tile at esp+0x14 and the this spill at esp+0x18, ours the reverse; both elements have weight 5 (slot_probe.py), so the order is the QSortColors tie between them; declaration order, queue position, tile scope and the exit-check forms measured without moving it. Everything else is identical

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
