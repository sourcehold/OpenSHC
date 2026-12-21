# MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand (0x004451C0)

- Score: **77.9%**
- Source: `src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp`

## Status line

Rebuilt block by block from the listing (no argument and the brazier's address-taken cost locals scoped to its arm give the original's tail calls): the mangonel/ballista and the five assembly point arms are separate copies, the flag and brazier arms share two locals (the original keeps the flag's frame, animation and height in the brazier's cost slots), two-call previews, the keep switch, the gate rotation chain and the three terrain queue calls as in the original. Left: which constants get registers (the original keeps 0 then 1 in ebx and 0 in ebp, ours 2 and 0), the final switch's decision tree (original root 324 with tables 66..177, 301..322 and 325..358; ours one table 175..358), the keep switch's default block placement, and the heads arm's tail call to nextRandomNumber1

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
