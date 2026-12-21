# renderGmOverlayBuilding (0x004E3980)

- Score: **86.8%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp`

## Status line

the goods-overlay image sums read the building field instead of the image local, which gives lea [image + first - 1] as in the original; remaining: the health-bar type checks reload buildingType for every compare where we keep it in a register, and the health image /10 is computed before the offset switch; armory goods offsets are added after the image-header terms (operand association); a few spots keep 0 in a register where the original uses an immediate

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    20 jle      ->    35 xor ebx, ebx                       ours    20 ->    36 movzx eax, word ptr [ebp + G]      src 65
target  orig    22 jge      ->    35 xor ebx, ebx                       ours    22 ->    36 movzx eax, word ptr [ebp + G]      src 68
target  orig  1526 jmp      ->  1530 mov dword ptr [esp+N], ecx         ours  1527 ->  1532 mov dword ptr [esp+N], edx         src 805
target  orig  1536 je       ->  1565 mov eax, dword ptr [ebp + G]       ours  1537 ->  1565 mov eax, dword ptr [ebp + G]       src 813
target  orig  1538 jne      ->  1565 mov eax, dword ptr [ebp + G]       ours  1539 ->  1564 mov ecx, dword ptr [esp+N]         src 813
target  orig  1567 je       ->  1597 mov eax, dword ptr [ebp + G]       ours  1597 ->  1625 mov eax, dword ptr [ebp + G]       src 829
target  orig  1570 jne      ->  1597 mov eax, dword ptr [ebp + G]       ours  1599 ->  1625 mov eax, dword ptr [ebp + G]       src 829
target  orig  1599 je       ->  1629 mov ecx, dword ptr [ebp + G]       ours  1627 ->  1654 mov ecx, dword ptr [esp+N]         src 837
target  orig  1602 jne      ->  1629 mov ecx, dword ptr [ebp + G]       ours  1629 ->  1654 mov ecx, dword ptr [esp+N]         src 837
target  orig  2209 ja       ->  2223 cmp ebx, 0xa                       ours  2191 ->  2205 mov eax, 0x51eb851f                src 1179
target  orig  2213 jmp      ->  2223 cmp ebx, 0xa                       ours  2195 ->  2205 mov eax, 0x51eb851f                src 1182
target  orig  2215 jmp      ->  2223 cmp ebx, 0xa                       ours  2197 ->  2205 mov eax, 0x51eb851f                src 1186
target  orig  2217 jmp      ->  2223 cmp ebx, 0xa                       ours  2199 ->  2205 mov eax, 0x51eb851f                src 1189
target  orig  2219 jmp      ->  2223 cmp ebx, 0xa                       ours  2201 ->  2205 mov eax, 0x51eb851f                src 1192
target  orig  2221 jmp      ->  2223 cmp ebx, 0xa                       ours  2203 ->  2205 mov eax, 0x51eb851f                src 1195
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
