# RenderStatusMenu_Army (0x00447FA0)

- Score: **93.3%**
- Source: `src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp`

## Status line

arms rebuilt in the original's layout (troops arm last, the % call in each bonus arm); the title call in three identical arms of an arbitrary test (match-driven: the constant 0 then holds ebx for the whole function, as in the original, and firstGroupIcon stays in its stack slot). Left: the original keeps the constant 1 in edi in the two bonus arms (ours uses immediates), adds 25 to top in place in the troops arm (ours a new register), and computes the title's y in eax keeping y in edi (ours adds in place); 6 bytes too long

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

## Second pass (2026-12-22: 75.5 -> 93.3, 39 -> 6 bytes too long)

Read with `color_probe.py <unit wrapper> --name RenderStatusMenu_Army` (full trace). Register numbers in the
`legal=` masks: 0x10 ebx, 0x40 ebp, 0x80 esi, 0x100 edi.

- Round one is the same in both: x esi, i edi, the loop's two induction temps ebp and ebx. Everything else is
  decided on pieces in round two, by key: firstGroupIcon's piece from its definition to the loop (key 24,
  benefit 2, only ebx legal), the constant 1 (18), the constant 0 (16, 45 references). So firstGroupIcon took ebx
  in front of the loop and the zero went to ecx with reloads after every call.
- A constant earns key only where it is stored to or compared with memory, times the number of candidates in
  that block. The store `drawBufferChoiceValue = 0` sits in the block of the title call (about ten candidates).
  Written three times (identical arms of a range test), it counts three times until the arms are merged late:
  the zero then outranks both. Two arms are not enough for the merge to be complete (the arms end up with
  different scratch registers); three arms, with `x + 25` in a local in front, merge to the original's code.
  The test must be on a register value (`x > 4`, `x > 2`): a global leaves a dead load behind.
- Not it: memory homes (dead address-taking) for firstGroupIcon, nudge, groupSize, top in any combination; arms
  around the zero stores only, around the counter reset, or around `nudge = 0`.

## Still open (three places, all about edi)

1. The constant 1 lives in edi in the two fear-factor arms of the original (`mov edi, 1`, the store to
   renderPlusSignForNumbers, two pushes, and the shared `drawBufferChoiceValue = 1` after the arms). Ours has
   immediates: the 1 is cut into one piece per arm with benefit 0 (`num=5/f/24/25` in the trace); a register that
   holds only a constant needs benefit 3. The original's piece includes the store after the arms.
2. Troops arm: the original has `add ebp, 0x19; push ebp` (top is dead), ours `lea edi, [ebp+0x19]; push edi`.
3. Title: the original has `lea eax, [edi+0x1d3]; push eax` (y stays in edi), ours `add edi, 0x1d3; push edi`.
   `top + 20`, `top = y + 447` and reading the global y in the call all undo the zero's ebx.

