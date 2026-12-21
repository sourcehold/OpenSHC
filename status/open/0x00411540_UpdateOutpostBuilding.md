# UpdateOutpostBuilding (0x00411540)

- Score: **96.8%**
- Source: `src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp`

## Status line

size and layout match; left: the garrison scan builds centerY in the register of the half width (add eax, esi) in the original, ours in the register of y, and the tribeID/index spill order differs after it

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   390 jge      ->   427 cmp ecx, 0x64                      ours   390 ->   430 add word ptr [eax + G], 0x1        src 234
target  orig   698 jle      ->   725 mov ecx, dword ptr [esp+N]         ours   699 ->   726 mov ecx, dword ptr [esp+N]         src 388
target  orig   701 jne      ->   725 mov ecx, dword ptr [esp+N]         ours   702 ->   726 mov ecx, dword ptr [esp+N]         src 388
target  orig   704 je       ->   726 mov edx, dword ptr [esp+N]         ours   705 ->   727 mov eax, dword ptr [G]             src 388
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
