# MenuItemActionHandler_General_CreateEventCallbackFunction (0x004C1770)

- Score: **97.1%**
- Source: `src/OpenSHC/UI/MenuItems/EditScenario/MenuItemActionHandler_General_CreateEventCallbackFunction.cpp`

## Status line

jmp displacement to the tail-called clearAnyOtherModalDialogs differs; loop-top alignment pad

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/EditScenario/MenuItemActionHandler_General_CreateEventCallbackFunction.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/EditScenario/MenuItemActionHandler_General_CreateEventCallbackFunction.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/EditScenario/MenuItemActionHandler_General_CreateEventCallbackFunction.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
