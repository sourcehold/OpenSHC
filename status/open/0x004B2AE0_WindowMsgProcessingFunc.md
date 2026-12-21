# WindowMsgProcessingFunc (0x004B2AE0)

- Score: **94.7%**
- Source: `src/OpenSHC/Global/WindowMsgProcessingFunc.cpp`

## Status line

the Z zoom toggle no longer shares the WM_PAINT tail (constant 2 held in esi); the hotkey search reads its first unit with mov where the original uses lea + mov; ESC and cross-switch F-key and Ctrl+Alt+digit paths still share code through goto

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Global/WindowMsgProcessingFunc.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Global/WindowMsgProcessingFunc.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Global/WindowMsgProcessingFunc.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig  1816 je       ->  1810 add ecx, ebp                       ours  1814 ->  1806 add ecx, ebp                       src 1346
target  orig  1880 je       ->  2167 mov eax, ecx                       ours  1877 ->  2164 push 0x0                           src 152
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
