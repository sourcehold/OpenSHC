# processDamageToBuilding (0x00516B80)

- Score: **90.6%**
- Source: `src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp`

## Status line

the gatehouse's sound call goes through a linker alias, so it keeps its own copy as in the original; left: the original holds the constant 1 in a register through the player statistics, and stack slots; destroyed is volatile; reading owner into its local before the rebuild-delay test (as the original loads it) gives the constant 1 in edx and 707/707 instructions, but owner then takes ebx and playerID eax, the reverse of the original (in-unit 0.9483 -> 0.8769, kind 0.9866 -> 0.9590), and the auto search toward owner=eax,playerID=ebx only finds a swap of the burned/weighted stores that leaves the original's store order

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   246 ja       ->   254 mov ebx, dword ptr [esp+N]         ours   246 ->   253 mov eax, dword ptr [esp+N]         src 150
target  orig   272 jne      ->   276 movsx eax, word ptr [esi + G]      ours   271 ->   275 cmp dword ptr [esp+N], 0x1         src 175
target  orig   290 jle      ->   293 add dword ptr [ebx*4 + G], edx     ours   288 ->   291 mov eax, dword ptr [esp+N]         src 189
target  orig   306 ja       ->   315 push ebx                           ours   304 ->   313 mov edx, dword ptr [esp+N]         src 196
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
