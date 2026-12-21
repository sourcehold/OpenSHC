# RenderPlayerInfoOnHoverDisplayElement (0x004B0390)

- Score: **92.2%**
- Source: `src/OpenSHC/UI/DisplayElements/RenderPlayerInfoOnHoverDisplayElement.cpp`

## Status line

the original zeroes blendStrength (push edi; xor edi, edi) after the modal-dialog return, ours at entry (declared there, its benefit drops below posX and it gets edi as in the original; declared late it is served first and takes esi); the original updates posX right after the text render, before the currentPlayerFullIDArray test, ours after it (written right after the render, halfWidth is sunk past the render call)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/DisplayElements/RenderPlayerInfoOnHoverDisplayElement.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/DisplayElements/RenderPlayerInfoOnHoverDisplayElement.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/DisplayElements/RenderPlayerInfoOnHoverDisplayElement.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig     7 jne      ->   325 pop ebx                            ours     9 ->   325 pop edi                            src 53
target  orig     9 jne      ->   325 pop ebx                            ours    11 ->   325 pop edi                            src 55
target  orig    36 je       ->   324 pop ebp                            ours    38 ->   324 pop ebp                            src 80
target  orig    38 je       ->   324 pop ebp                            ours    40 ->   324 pop ebp                            src 82
target  orig    40 je       ->   324 pop ebp                            ours    42 ->   324 pop ebp                            src 84
target  orig    45 je       ->   324 pop ebp                            ours    47 ->   324 pop ebp                            src 88
target  orig    59 je       ->   324 pop ebp                            ours    61 ->   324 pop ebp                            src 75
target  orig    61 jne      ->    66 push edi                           ours    63 ->    69 cmp ecx, ebx                       src 93
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
