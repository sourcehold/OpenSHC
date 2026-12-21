# handleMenuElementsCallbacks (0x004F4290)

- Score: **86.5%**
- Source: `src/OpenSHC/UI/MenuItem/handleMenuElementsCallbacks.cpp`
- Best raw score kept in `status/best-raw/0x004F4290_handleMenuElementsCallbacks.cpp` (see its header and README.md there)

## Status line

the thumb hit-test calls (counted: 85.5 since position.y is read volatile in the hover test instead of the slider arm, structurally closer: kind 0.9885 -> 0.9893, delta 5 -> 2; the 86.5 source is kept in status/best-raw): volatile reads stop MSVC from hoisting the x/y sums above the slider/scrollbar branch (the original shares only the menuPointer load). Left: each volatile operand is loaded first where the original loads the menu field first, and register allocation (lowest kept in ebx, not spilled)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItem/handleMenuElementsCallbacks.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItem/handleMenuElementsCallbacks.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItem/handleMenuElementsCallbacks.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   389 jle      ->   408 mov eax, dword ptr [esi + 0x10]    ours   388 ->   408 mov ecx, dword ptr [esi + 0x10]    src 260
target  orig   435 jmp      ->   446 mov ecx, G                         ours   434 ->   444 push eax                           src 282
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
