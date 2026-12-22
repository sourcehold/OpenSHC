# WindowMsgProcessingFunc (0x004B2AE0)

- Score: **98.9%**
- Source: `src/OpenSHC/Global/WindowMsgProcessingFunc.cpp`

## Status line

Size-exact, the instruction counts and kinds equal (2221). The hotkey search reads the entry by index twice (walking pointer and the address in a register of its own); WM_MOUSEMOVE stands behind WM_MBUTTONDOWN in the source so that WM_RBUTTONUP keeps the shared button-up tail. Left: from the special building assembly point store on, the scratch temporaries are one step off in the eax / ecx / edx rotation (registers only)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Global/WindowMsgProcessingFunc.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Global/WindowMsgProcessingFunc.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Global/WindowMsgProcessingFunc.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig  1816 je       ->  1810 add ecx, ebp                       ours  1814 ->  1806 add ecx, ebp                       src 1346
target  orig  1880 je       ->  2167 mov eax, ecx                       ours  1877 ->  2164 push 0x0                           src 152
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 94.7 -> 98.9; delta 9 -> 0, kind 1.0, 2221 instructions, size-exact)

1. **Hotkey search loop (Ctrl+Alt+digit).** `int i = 0; unitID = ...units[i].id; while (...units[i].id == -1)
   { i++; if (i >= 2500) break; unitID = ...units[i].id; }`. `units[i]` with `i` known to be 0 (not a literal
   `[0]`) gives the walking pointer; reading the entry twice (assignment plus loop test) costs no extra load but
   makes the address a register candidate of its own: `lea eax, [edx+G]; mov edx, [eax]`, a `mov eax, esi` copy
   and `mov eax, edx` in front of the `imul`. The block is the original's, registers included.
2. **`case WM_MOUSEMOVE` behind `case WM_MBUTTONDOWN` in the source.** The case hangs off the compare tree, not
   the jump table, so its code does not move; what moves is its `break` in the label's jump list. The original
   has the three button-up cases sharing one tail kept in WM_RBUTTONUP, with mouse move and the button-down cases
   as full copies; with mouse move first it became the kept copy.

Left, registers only: from `specialBuildingAssemblyPoints[wParam - 6] = ...` on, the scratch temporaries are one
step off in the eax / ecx / edx rotation (original eax, ecx, edx; ours edx, eax, ecx) through the mouse cases,
the wheel case and the `DefWindowProcA` argument loads. The first temporary of that statement takes the register
after the last argument `movsx` of the hotkey block. By the rotation rule (msvc-backend.md) one temporary too
many or too few is allocated somewhere in front of it.

Tried: pointer forms of the hotkey loop (fold back, or one walking pointer without the second address), a `for`
loop (unrolled by four), a struct copy of the entry (extra stores, larger frame); `goto` forms for the mouse
cases (the kept copy becomes WM_MBUTTONUP, or mouse move merges with WM_RBUTTONDOWN).

Seen with `tailmerge_probe.py`: `goto`s to a label right behind a switch come first in that label's list, ahead
of every `break`; once the kept block has merged, arms with only a short common tail are merged too and are then
used up, so which arms stay separate depends on whether they come before or after the first full merge.
