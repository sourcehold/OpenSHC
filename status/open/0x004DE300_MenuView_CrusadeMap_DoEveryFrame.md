# MenuView_CrusadeMap_DoEveryFrame (0x004DE300)

- Score: **99.6%**
- Source: `src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp`

## Status line

Reimplemented, matching with registers ignored (regmatch.py: no line differs once register names are folded; reccmp raw 99.5, status was 91.8%); the three "Crusader Trail Completed!" texts take their y and x as locals in front of the call that nests getText (the compiler merges the three copies into one block, and its temporaries set the scratch-register rotation of the warchest and extreme loops), one loop counter and one marker index serve the three trails; left: base/index order of six lea in the first-edition and extreme progress blocks ([edi + ecx - 0x1a] against our [ecx + edi - 0x1a]); vanishing tests found by the sweep (99.6)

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
