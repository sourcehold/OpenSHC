# RenderStatusMenu_Army (0x00447FA0)

- Score: **77.4%**
- Source: `src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp`
- Best raw score kept in `status/best-raw/0x00447FA0_RenderStatusMenu_Army.cpp` (see its header and README.md there)

## Status line

(counted: 75.5 since the fear factor is tested as > 0, the original's compare against its zero register, structurally closer: kind 0.9554 -> 0.9590, delta 6 -> 6; the 77.4% source is kept in status/best-raw) arms rebuilt in the original's layout (troops arm last, the % call in each bonus arm); left: which constant gets the callee-saved registers - the original keeps 0 in ebx throughout (firstGroupIcon spilled) and 1 in edi in the bonus arms, ours keeps 1 and firstGroupIcon in ebx

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22, looked at, not changed)

The original keeps the constant 0 in ebx for the whole function, lends ebx to `firstGroupIcon` inside the icon
loop (`mov ebx, [esp+0x20]` after the loop's pretest, `xor ebx, ebx` after the loop) and has 1 in edi in the
bonus arms. Ours gives ebx to `firstGroupIcon` and to 1.

- A memory home for `firstGroupIcon` (address taken in dead code) is not it: ebx then goes to the loop's `i * 46`
  temp and to the constant 1, the frame shrinks to 0x10 and kind falls 0.9590 -> 0.9254.
- Keys in that variant (`color_probe.py WRAPPER --name RenderStatusMenu_Army --uses --postspill`): the constant 1
  has 3, the constant 0 has -6, the `i * 46` temp 93, `top` 92. So two things have to change: the zero has to
  outrank the 1 (nine units; one more store of 0 to memory in a block with many values, or one reference of 1
  less), and the loop temp must not take ebx in the first round.
- A constant earns key only where it is stored to or compared with memory; pushes and register operands earn
  nothing but save the penalty for a block it is not referenced in (msvc-backend.md, colouring key sections).

Idea: look for the crowded instruction (msvc-backend.md, "One crowded instruction decides a whole allocation"):
the original reloads `firstGroupIcon` into ebx right after the loop's pretest, so the split is at the loop head.
