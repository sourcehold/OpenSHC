# MenuView_CrusadeMap_DoEveryFrame (0x004DE300)

- Score: **99.6%**
- Source: `src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp`

## Status line

Reimplemented, matching with registers ignored (regmatch.py: no line differs once register names are folded; reccmp raw 99.5, status was 91.8%); the three "Crusader Trail Completed!" texts take their y and x as locals in front of the call that nests getText (the compiler merges the three copies into one block, and its temporaries set the scratch-register rotation of the warchest and extreme loops), one loop counter and one marker index serve the three trails; left: base/index order of six lea in the first-edition and extreme progress blocks ([edi + ecx - 0x1a] against our [ecx + edi - 0x1a]); vanishing tests found by the sweep

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings



## Agent pass (2026-12-22: 91.4 -> 99.3; delta 2 -> 0, kind 1.0, 1129 instructions, size-exact, the original's registers)

The status line's old diagnosis ("the original hoists the Pos[i][1] load") was a symptom. The load above the
`je` is a head merge after register allocation and happens only when both arms hold `Pos[i][1]` in the same
scratch register; ours was one step off in the eax / ecx / edx rotation through the warchest and extreme loops,
and the cause sat in the "Crusader Trail Completed!" block in front of each loop.

1. In all three completed blocks `W + 220` and `H + 574` are named locals (`completedY`, `completedX`, in that
   order). Named locals are colouring candidates and take no step of the rotation; the loops then start on ecx,
   the arms agree and the head merge happens.
2. The skirmish trail name's three arguments are the named locals `textY`, `textX`, `textIndex`, and the same
   three variables are reused for the month text further down. The locals fix that statement's registers; the
   reuse restores the operand order of one `add` pair in the extreme loop's else arm (three separate locals left
   it swapped).

## Still open (after this pass)

Eight `lea` in the three progress blocks behind the loops (source lines about 159 / 162, 285 / 288, 408 / 411)
have base and index swapped (`[edi + ecx - 0x1a]` against `[ecx + edi - 0x1a]`), same size. The source operand
order does not decide it (`left + P + 10`, `P + left + 10`, `left + 10 + P` are byte-identical);
`tuple_dump.py` shows the order as written at `initial` and reassociated by `prelower`. It moved with the number
and identity of locals elsewhere in the function.

Tried: a shared `y = Pos[i][1]` in front of the -1200 test (stack slot, delta 4); one completed block for the
three trails (also delta 0, no better); `goto completed` (the epilogue is duplicated, delta 16).

Added 2026-12-23: the eight `lea` are the trail position sums (`position[0] + 10 + left`, `position[1] - 26 +
top`); the original has the position as base for x and `top` as base for y. The order of the operands in the
source (six spellings) changes nothing. Two vanishing tests on `lordFrame` around the draw buffer store flip
two of the eight, so base and index follow the candidates' order, not the expression.

## Vanishing-test sweep over the four `lea` (2026-12-24, scratch folder `cm`)

Left in the full build: block 1 (lines 170 / 173) y sum, original `[top + position]`, ours `[position + top]`;
block 2 (294 / 297) x sum, original `[position + left]`, ours `[left + position]`. `sbs_rows.py` hides these
(base / index swaps); compare the `lea` rows of the side-by-side directly. `tuple_dump.py`: at `prelower` all
sums are `[mem], local` alike; the order differs from `codegen` on (block 2 x: `lea [left + load + 10]`).

Three identical arms around single statements (armsweep, tests on lordFrame / i / left / top / next at lines
147, 176, 178, 279, 280, 300, 302, 402, 423, 425, 439, 120) flip whole blocks: tests on lordFrame at 176 / 178 or
on left at 176 / 178 fix block 2 but flip block 3's x pair (lines 412 / 415); tests on top or left elsewhere swap
esi / edi for top / left everywhere. Pairs of placements (72): top at 302 + left at 178 fixes block 2 and keeps
block 3 (2 `lea` left), but `next` changes from esi to edi in block 1 (14 instructions; raw 0.9894 -> 0.9814).
Adding a third placement to that pair (35 tries) never moves block 1. Block 1's y pair moved in none of these,
nor with an unused local (four places), `int` / `long` for progress, or top declared before left.
Arms around block 1's own `progress` declaration (tests on lordFrame, left or next) flip block 1's x pair, never
its y pair; the same at block 2's declaration (line 290) changes nothing there.
Two placements (scratch folder `cm8`): arms on left at line 178 plus arms on lordFrame / next / iconShift around
each other one-line statement (102 variants): at best block 1's y pair is left (2 `lea`), always with `next` in
edi instead of esi (0.9814 against 0.9894).

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

### lea operand order and candidate numbers (2026-12-24, scratch folder `cm9`)

GreatestLord's `lea` pair flipped once its two locals' candidate numbers swapped (the higher number is the base).
Here (`color_probe.py --uses-full`) block 1 is `lea [c87(SkirmishTrailMissionPositions[34][1]) + c52(top) - 26]`:
the enregistered global has the higher number, and globals are numbered after the locals; arms with tests on
that global in front of top's definition (lines 53-92) do not lower its number (c8b against c57 for top) and
flip other `lea`s instead (6 rows). top written inline (a CSE temporary) changes everything (1160 instructions).
Block 2 (`[c59(left) + t1860 + 10]`, a load temporary second) does not follow the number rule (line 115 has the
same form with the temporary first); the five spellings of `[progress][0] + 10 + left` give identical code.

Block 1 spellings (scratch folder `cm10`): `+ (top - 26)` gives identical code (still `[ecx + edi - 0x1a]`); a copy
`int const markerTop = top;` in front of the marker calls (a later candidate number for the top side) changes the
code (0.9876); the whole y sum in a local changes it more (0.9433, 1127 instructions).

FactCanonSort (fgootje-43's `factsort_probe.py`, 2026-12-24): every add with top / left puts the load first
(load keys 0x103xxxx-0x104xxxx, top 0x100c0 = number 6, left 0x100a0 = number 5), in the swapped blocks and in the
matching ones alike; a user variable sorts in front of a load only with a far higher key, so symbol numbers do not
decide these four `lea`s. The swap comes later (candidate numbers at codegen, above).

Read-write barrier sweep (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement, scratch folder `rwb`): none above 0.9894.

Byte-sized vanishing tests (2026-12-24, `(char)(v) == n` in place of one existing test, scratch folder `byte`): the existing test byte-sized: 0.8981 (now 0.9894).
