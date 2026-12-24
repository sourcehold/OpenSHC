# drawMinimap (0x004B66C0)

- Score: **99.9%**
- Source: `src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp`

## Status line

Two reloads at the first unit loop's back edge are swapped (a tie that moves with the declaration count)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MinimapViewState/drawMinimap.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_mini`)

The whole difference: in the preheader of the first unit loop (`for (offsetX = 0; offsetX < widthFactor; ...)`,
the `scale == 1` arm of the first pass) the original reloads `widthFactor` (edi) and then `heightFactor` (ebx);
ours the other way round. In the same loop of the second pass the original has height first, as ours has in
both. Same registers, same instructions.

Mechanism (`color_probe.py`, rounds): both parameters are spilled and re-split per loop, each piece with one
legal register. Ours colours the pieces in the rounds h, xPos, w for one loop (rounds 11, 12, 13) and h, xPos, w
for the other (13, 14, 15); the reload of a piece coloured in an earlier round is inserted first, and within a
round they go in candidate number order (`enter_probe.py`). The original's first loop therefore had its height
piece coloured no earlier than its width piece: ebx was still taken in that loop when the width piece got edi.

Without effect (unit compile identical): `shift_sweep.py` over all 64 TU symbol counts (so it is not the TU
count, despite the old status text), an extra named copy of a parameter in four places, a named copy of
`heightFactor` for one loop (inside or in front of the loop). Vanishing tests around an explicit `++offsetX`
(three identical arms, tests on widthFactor / heightFactor / xPos / width) change the frame size (0x5c against
0x58) or which value holds edi; in the second loop they flip that loop's order, so the order does react to the
loop's block structure.

Next: find what holds ebx across the first loop in round 11 of the original but not in ours (the candidates in
ebx are quarterMargin, two strength-reduced row temporaries and `scale`), i.e. make the first pass's ebx holder
longer-lived or heavier than the second pass's.

## Padding scan in the wrapper (2026-12-24)

Correction to the line above: the order does move with the symbol count once the file is compiled in its own
wrapper. `drawMinimap.cpp N` in cmake/unit-padding.txt (configure once, then rewrite the typedef lines of
`build-RelWithDebInfo/function-visibility-units/unit_066.cpp` and unit-compile; ebp offsets filtered out of the
side-by-side because ours prints them symbolically): N = 0-4, 29-41, 62: the line 374 pair (heightFactor /
widthFactor) is swapped; N = 10-28: the line 378 pair is swapped instead; 5-9 and 42-44: line 378 and a pair at
line 495; 45-60: both. No N gives both loops the original's order (the full build at N = 17 confirms: line 374
right, line 378 swapped), so padding alone cannot finish it and no line was added.
`real_shift_sweep.py` cannot see this (its ratio stays 0.6478 at all shifts because of the symbolic offsets);
`enter_probe.py --shift N` shows the first pair's order directly.

Completed scan (2026-12-24): N = 13-16, 18-27: line 378 only; 49-59 (odd): both; 61, 63: line 374 only. So no
N in 0-63 gives both. The line 378 pair is the exit edge of the inner pixel loop of the first pass: reloads of
widthFactor (edi, `[ebp+0x24]`) and xPos (edx, `[ebp+0x8]`); original widthFactor first. With N = 17 (line 374
right) three vanishing arms around `baseX = ...` / `baseY = ...` of the first pass (tests on widthFactor,
heightFactor, xPos, yPos, scale, pixelX, pixelY, width) either change the code (944-950 instructions) or leave
the pair as it is (`scale`, constant in that arm).
