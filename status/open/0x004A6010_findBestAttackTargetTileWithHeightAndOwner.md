# findBestAttackTargetTileWithHeightAndOwner (0x004A6010)

- Score: **98.6%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/findBestAttackTargetTileWithHeightAndOwner.cpp`

## Status line

The arc count loads the low byte of currentDistance with movsx in the original, movzx in ours (a late peephole turns our mov al + and into movzx), which also moves its store behind the arc row lea; two dozen spellings of the count measured (casts, char lvalue, ternary, if, modulo, locals)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBestAttackTargetTileWithHeightAndOwner.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBestAttackTargetTileWithHeightAndOwner.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBestAttackTargetTileWithHeightAndOwner.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    84 jne      ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours    84 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 90
target  orig    95 jne      ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours    95 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 95
target  orig    97 jne      ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours    97 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 95
target  orig   116 je       ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   116 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   118 je       ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   118 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   120 jge      ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   120 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   123 je       ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   123 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   128 je       ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   128 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   131 jne      ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   131 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   138 je       ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   138 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   140 jne      ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   140 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 125
target  orig   159 jge      ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   159 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 141
target  orig   171 jg       ->   177 movsx eax, byte ptr [esi + 0x1bb14 ours   171 ->   177 movzx eax, byte ptr [esi + 0x1bb14 src 141
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
