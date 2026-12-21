# UpdateArmory (0x00412730)

- Score: **85.6%**
- Source: `src/OpenSHC/Map/Buildings/UpdateArmory.cpp`
- Best raw score kept in `status/best-raw/0x00412730_UpdateArmory.cpp` (see its header and README.md there)

## Status line

size matches (counted: 85.1 since the bow/crossbow countdown and flag stores moved, structurally closer: kind 0.830 -> 0.903, delta 28 -> 25; the 85.6 source is kept in status/best-raw); left: the original keeps sprite = 1 in a stack slot from the entry (sub esp, 0x20), ours sets it at the loop (moving it up grows the function and scores lower), and the register allocation follows from that

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateArmory.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateArmory.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateArmory.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    39 jle      ->    57 cmp dword ptr [esi + G], 0x0       ours    38 ->    58 mov ebx, 0x1                       src 43
target  orig    48 je       ->    57 cmp dword ptr [esi + G], 0x0       ours    47 ->    58 mov ebx, 0x1                       src 43
target  orig    59 jle      ->    78 mov eax, dword ptr [esi + G]       ours    60 ->    79 cmp dword ptr [esi + G], 0x0       src 53
target  orig    68 je       ->    78 mov eax, dword ptr [esi + G]       ours    69 ->    79 cmp dword ptr [esi + G], 0x0       src 53
target  orig   200 je       ->   205 push edi                           ours   200 ->   205 mov ebx, dword ptr [esp+N]         src 118
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
