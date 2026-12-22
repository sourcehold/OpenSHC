# RenderGreatestLordScreen (0x004D5810)

- Score: **99.9%**
- Source: `src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp`

## Status line

The group text calls go through an inline helper (its parameters are coloured as named values, as in the original); the icon offsets are written at each use; left: in the first loop's preheader the matrix row pointer is loaded after the eight zero stores (original: before them)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/Campaign/RenderGreatestLordScreen.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 75.4 -> 99.9; delta 10 -> 1, kind 0.9996, 1264 instructions against 1265)

1. **Inline helper `renderGroupText(section, index, x, y, ...)`** around
   `renderTextToScreen(getTextStringInGroupAtOffset(section, index), ...)`, used for all thirteen such calls. As
   parameters of an inlined function the coordinates, section and index are named values (definition plus use,
   key about 92) and are coloured, lowest legal register first; written inline they are single-use loads (key
   about 46) that take scratch registers in rotation. It fixed the mission text block, the Extreme score block
   and the "www.fireflyworlds.com" call at once. Hand-written locals in each arm in the order menuY, menuX,
   index, section gave the same code for one block: the helper's parameters evaluated right to left, which is
   what pointed to an inline function.
2. `iconY` removed: `y - 20`, `y - 23`, `y - 18` written at each use with only `y += 45` at the loop end. The
   compiler makes `y - 18` a stepped register of its own (`add ebx, 0x2d`) and the other two `[ebx-2]`,
   `[ebx-5]`, as the original does.
3. `player = 1;` in front of each `memset` with `for (; ...)`: the inlined memset's zero takes the lowest free
   scratch register at its place, so the counter assigned first moves it from eax to ecx.
4. `names[player]` written in both calls (no `name` pointer local): `imul edx; lea edi, [edx+table]`.
5. `int iconX = x;` in front of the draw-buffer store: `mov edi, ebp` ahead of the store.

## Still open (after this pass)

In the first loop's preheader the original has `mov eax, 1; mov edx, <matrix row>; eight zero stores`; ours has
the row pointer after the stores. Same instructions, registers and size. Tried: eight explicit assignments, a
zeroing loop with its own or the shared counter, the memset in the for-init, the memset in front of
`player = 1`. Not tried: an explicit walking row pointer. The one missing instruction of the unit diff is the
original's `jmp` over loop-alignment padding at 0x4D5982 (not code of ours to write).
