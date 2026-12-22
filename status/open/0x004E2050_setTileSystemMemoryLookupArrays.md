# setTileSystemMemoryLookupArrays (0x004E2050)

- Score: **72.7%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp`
- Best raw score kept in `status/best-raw/0x004E2050_setTileSystemMemoryLookupArrays.cpp` (see its header and README.md there)

## Status line

kind 0.913/delta 3: orientation 6 inner2 counter merged into x by us (original keeps its own spilled counter, trip count still 201), orientation 4 exit values of column/rowBase not folded (original tail uses y=0 and lea -1, add -1), reg alloc (this in ebp, orientation 6 first loop registers renamed) (counted: 59.9 since the orientation 6 loop counter is the original's `lea r, [d + 199]` / `sub [mem], 1` / `jns`, structurally closer: kind 0.9532 -> 0.9766, delta 4 -> 3; the 72.7% source is kept in status/best-raw)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/setTileSystemMemoryLookupArrays.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: counted 59.9, status stays 72.7; kind 0.9532 -> 0.9766, delta 4 -> 3)

The raw score fell because `screenIndex` now sits in esi where the original has ecx from orientation 6 on; the
structure is closer. The 72.7% source is `status/best-raw/0x004E2050_setTileSystemMemoryLookupArrays.cpp`.

- **Orientation 6, second inner loop:** the counter is the original's `lea r, [d + 0xc7]` / `sub [mem], 1` /
  `jns` with the trip count still known. Form: `int nextStartX = startX + 1; x = startX + 1;` (spelled out, not
  `x = nextStartX`), `y = (x - startX + startY) * LIMIT - LIMIT;`,
  `for (int n = HALF_MAP; n >= 0; n--, x--) { ...; y -= LIMIT; }`, `startX = nextStartX;`. `n` has a constant
  trip count and no other use, so the test moves onto `x`; with `x`'s start visible as `startX + 1` the counter
  starts at the unfolded `(startX + 1) - startX + 199`, sharing the difference with `y`'s initialiser.
- Orientation 6, first inner loop: `x = startX`, `nextStartX` computed after it (`lea edi, [edx + 1]`).
- Orientation 2: `nextStartColumn` declared below the first inner loop; that section is the original's apart
  from a register permutation and one `mov eax, edi`.

## Still open (after this pass)

1. Orientation 6 preheader: ours copies `x` first and derives the difference from it; the original derives it
   from the `startX + 1` value and copies `x` last. `x` has four references in ours (key 216) against an
   inferred three, is served before `screenIndex` (197) and takes ecx: the ecx / esi permutation.
2. In that loop `sub y` and `sub x` are in the other order. Orientation 0: x and y swap registers. Function
   start: `lea ebx, [esi + 2]` two instructions early.

Tried: the counter written explicitly, loops bounded on `x`, `y` computed from `x` in the loop (the -400 folds
into the displacement), one `n` for both loops, `startX++` at the end: all delta 6 or more, or the counter in a
register.
