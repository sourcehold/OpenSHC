# updateGatePassagePathLinkage (0x00499FA0)

- Score: **97.6%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp`

## Status line

the horizontal half: the original loads y into ebx and forms the row with lea edx, [ebx + eax]; ours loads y into edx and adds half to it (one byte shorter); the other 142 instructions are the same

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

## Second pair solved: the lookup written out for each read (2026-12-24, 95.1 -> 97.6)

`translationMatrix[y + half].addXgetTile + xEnd` is written out for the height, the other height (`- 1`) and the
tile, as the vertical half already does. The row value then has further uses when the registers are coloured, so it
keeps edx and the tile becomes `lea eax, [edx + edi]` with `blocked` copied behind the row load. The two vanishing
tests on y are not needed for this and are gone; with them the row was formed with lea but in other registers.

Left: `movsx ebx, y; lea edx, [ebx + eax]` against our `movsx edx, y; add edx, eax`. None better: 960 further forms
(the row as `half + y`, without a local, or as a change of y or xEnd in place; field reads in place of the x, y and
phase locals; any of the locals defined at the top of the function, with and without a start value, in any order; short, unsigned
and int locals mixed: `short y` adds two instructions).

### Byte-sized test puts y in ebx (2026-12-24, 96.2 -> 97.6)

On the form with the barrier and the vanishing tests, which is not the present one; it solves the pair named as left above.

fgootje-43's lever (a vanishing byte-sized test limits a variable to eax/ebx/ecx/edx): the first of the two `y` tests as `(char)y == 77` (scratch folder `gate8`; `unsigned char` or `signed char` the same) moves y from ebp to ebx and the row `lea` matches, but swaps ebp / ebx in the height compare (0.9514). An arm sweep on top (`gate9`, 240 variants) fixes that with three identical arms on blocked, height or tile around the first `PathLinkageLayer[tile] &= ~0x40` (0.9861, kind 0.9931, delta 2). Full build 96.2 -> 97.6, nothing else changes.

Left row (2026-12-24, on the 97.6 form): arm sweep with tests and byte-sized tests on nine variables (`gate10`, 756
variants): none above 0.9861. The row in a named local in front of the phase test (with or without a barrier), or
the tile assigned first and `+= xEnd` after: 0.9583, kind 0.9792; the phase test behind the tile: 0.9514.
