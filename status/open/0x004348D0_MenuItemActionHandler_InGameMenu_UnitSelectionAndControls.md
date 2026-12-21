# MenuItemActionHandler_InGameMenu_UnitSelectionAndControls (0x004348D0)

- Score: **68.0%**
- Source: `src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp`

## Status line

Register allocation and code layout differ; the 20 gotos left reach blocks the original shares, or leave a loop or switch where a break would run a test the original skips

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
