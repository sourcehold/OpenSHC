# MenuItemActionHandler_NewEventAction_Main (0x004B9C00)

- Score: **97.4%**
- Source: `src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp`

## Status line

One instruction differs: the current event's address is formed with add where the original has lea, which moves the jump table's targets by a byte; the lea comes from the direct form (the compare and store through the CSE'd address), but that form swaps eax/ecx for the id and the address through the whole block (also with the compare reversed, == with else, or button -= 128)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
