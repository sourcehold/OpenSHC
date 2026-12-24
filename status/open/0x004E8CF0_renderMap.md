# renderMap (0x004E8CF0)

- Score: **95.7%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp`

## Status line

one local per value, layers and fields read directly, one innerColumn and one column counter for all passes, the row start in one variable, the pillar picture read once into a local behind the wall arm, both arms of the owner test draw the floater in each floater loop; nearly all that remains is registers and stack slots: the first entity loop keeps the tile in ebp where the original has the ground offset (DAT_RenderMap_YOffset), the flat view flag is in ebx as in the original; _flatView's zero in front of the flat pictures is in eax instead of esi; the view height and the unit ID have each other's stack slot; the picture part behind the entities has ecx and edx turned; four sums subtract the two offsets in the other order. The reading hangs on the number of locals in the whole function

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderMap.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Open

3,791 of 3,792 instructions are there, and all eight jump tables lead to the original's arms. What differs is
registers, stack slots and the order of a few sums:

1. **First entity loop.** The original has `DAT_RenderMap_YOffset` in ebp and reloads the tile from its slot; ours has
   the tile in ebp. In the compiler's colouring the tile is served before the y offset is split into small pieces.
   The original's split needs one value (the crow step) to empty the candidate lists of the zoom flag, the sync
   status and the y offset at once. In ours the flat view flag is served in front of the crow step and the three
   are emptied one after the other. With the crow step forced to the front in the debugger the loop is right, but
   the tile leaves ebp in the second entity loop and in the picture part behind it.
2. The zero of `_flatView` in front of the flat pictures is in eax instead of esi.
3. The view height and the unit ID have each other's stack slot.
4. The picture part behind the entities has ecx and edx exchanged.
5. Four sums subtract the two offsets in the other order.

## Tried without gain

- 88 shapes of the two entity loops (for, while, do, breaks and continues).
- The statement orders of the ballista cases, nine shapes of the flat wall arm.
- Two separate, equal cases for the two ballistas give the original's two constants there and 0.1 points. Left out:
  nothing else speaks for two cases.

## Before an edit

- The reading hangs on the number of locals in the whole function, because the compiler orders sums and ties by a hash
  of the symbol number. This text reads the same with up to 2 locals more, 0.4 points less with 3 to 10, about 13
  points less with 12 or more, and 14 points less with two fewer.
- `flatImages` (three blocks) is a local for that reason only and says nothing about the original.
- The second entity loop needs its `if` around the `do/while`. As a while loop the function loses 13 points.
