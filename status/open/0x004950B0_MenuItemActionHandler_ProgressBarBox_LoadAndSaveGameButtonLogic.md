# MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic (0x004950B0)

- Score: **92.9%**
- Source: `src/OpenSHC/UI/MenuItems/ProgressBarBox/MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic.cpp`

## Status line

The multiplayer load arms share the map section setup and the resolve call after the if/else, so the .msv append is merged as in the original (structural ratio 0.92 -> 0.98); left: RegAssign's rotating scratch registers (eax/ecx/edx) through the load arms and the order of the extension's byte store against the push

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/ProgressBarBox/MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/ProgressBarBox/MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/ProgressBarBox/MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   213 jmp      ->   324 mov dword ptr [eax], edx           ours   217 ->   332 push 0xf                           src 137
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
