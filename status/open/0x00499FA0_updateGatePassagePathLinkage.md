# updateGatePassagePathLinkage (0x00499FA0)

- Score: **97.6%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp`

## Status line

y is kept alive past the row sum by two vanishing tests, the first of them byte-sized, which limits y to a byte register (ebx, as in the original) and forms the row with lea in its own register as in the original; three identical arms on blocked around the first linkage clear restore the original's registers in the height compare; a _ReadWriteBarrier() behind the second tile keeps that tile a value of its own (lea before its loads, as in the original); the second translation-row lookup is written half + y so it is not CSE'd with row; left: the second row load goes into eax (original edx, with the blocked copy after it)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Liveness lever tried (2026-12-23, source unchanged; scratch folder `me_gate`)

The original keeps y in ebx behind the row sum (`movsx ebx; lea edx, [ebx + eax]`) and forms the second tile
with `lea eax, [edx + edi]` in front of its two height loads; ours adds in place both times. Two vanishing
tests on y in front of three arms holding `xEnd = size + x` give the first `lea` but move the blocked flag and
the first height into other registers (145 instructions); the same on xEnd behind the second tile changes
nothing there. Neither taken.

## Second pair: why the tile is not formed with lea (2026-12-24)

Not a fold: `color_probe.py` shows the second pair's `tile` candidate (num 16) is never folded (the only FOLD is
num 21). The difference is coalescing: the original loads the translation row into edx while eax still holds
`blocked` (the `sete al`), then moves `blocked` to esi and forms the tile with `lea eax, [edx + edi]`; ours moves
`blocked` to esi first, loads the row into eax, and the tile becomes `add eax, edi` in the same register, with
the two layer loads in front of the add addressing `[eax + edi + G]`.

No effect or worse (unit compile): `real_shift_sweep.py` (no variation over 64 shifts); separate locals for
the second tile, height and otherHeight; three vanishing arms around the row/tile statement, the height load
or the otherHeight load, with tests on y, half, x, size, buildingID, xEnd, tile, phase or blocked (best:
height in arms on xEnd or tile, 6 rows, same as now).

## Where the blocked copy sits (2026-12-24, scratch folder `gate3`)

At `regalloc` (`tuple_dump.py`) ours reads `sete t580; mov blocked, t580; lea t609, [row*3]; mov t219, [row];
add t219, xEnd; mov tile, t219`: the setcc temporary dies at the copy, so the row temporary t219 takes eax (the
tile's register) and the add stays in place. The original's listing has the copy (`mov esi, eax`) behind the row
load, so there the setcc temporary was still live in eax, the row went to edx and the add became
`lea eax, [edx + edi]`. Moving the second `blocked` if/else behind the tile, the height or the other height (11-12
rows: the `sete` moves with it), a `closed` local before the tile copied into `blocked` behind it (12 rows,
same), a second variable `blocked2 = closed` behind the tile or the height, `blocked2` for the second pair, or
`blocked = phase == GP_CLOSED ? TRUE : FALSE` (6 rows each, the copy is propagated away) do not give it.
Sweep (scratch folder `gate4`): three identical arms around each one-line statement of the function (lines
23-100) with tests on y, x, half, size, buildingID, xEnd or tile (154 variants): 0.9583 at best (the current
form); the blocked copy stays in front of the row load.

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

The second tile (gate5/gate6): named as its own const local, with height/otherHeight renamed too, the code is identical;
`tuple_dump --at regalloc` shows the tile already as a single candidate whose loads read it directly (`[c4c(tile)]`), so
the original's `lea` is not a lost fold. Three-arm sweep on blocked / phase over every statement (70 variants): none
above 0.9583.

### Read-write barrier behind the second tile (2026-12-24, 95.8 -> 96.2)

`_ReadWriteBarrier()` right after `tile = ...[half + y].addXgetTile + xEnd;` (scratch folder `gate7`): the tile sum is no longer substituted into the two height loads, so it is formed first (`add eax, edi`, original `lea eax, [edx + edi]`) and the loads read `[eax + G]` as in the original. Unit compile 0.9583 -> 0.9722, kind 0.9861 -> 0.9931; full build 95.1 -> 96.2 (only this function changes). The barrier in front of the assignment, behind either load, or at the first tile is worse or the same; the row in a local, `tile += xEnd` or `xEnd + row` give the same code. Left: the row load goes into eax with the blocked copy before it (original edx, copy after).

### Byte-sized test puts y in ebx (2026-12-24, 96.2 -> 97.6)

fgootje-43's lever (a vanishing byte-sized test limits a variable to eax/ebx/ecx/edx): the first of the two `y` tests as `(char)y == 77` (scratch folder `gate8`; `unsigned char` or `signed char` the same) moves y from ebp to ebx and the row `lea` matches, but swaps ebp / ebx in the height compare (0.9514). An arm sweep on top (`gate9`, 240 variants) fixes that with three identical arms on blocked, height or tile around the first `PathLinkageLayer[tile] &= ~0x40` (0.9861, kind 0.9931, delta 2). Full build 96.2 -> 97.6, nothing else changes.

Left row (2026-12-24, on the 97.6 form): arm sweep with tests and byte-sized tests on nine variables (`gate10`, 756
variants): none above 0.9861. The row in a named local in front of the phase test (with or without a barrier), or
the tile assigned first and `+= xEnd` after: 0.9583, kind 0.9792; the phase test behind the tile: 0.9514.
