# mirrorPathLinkageToNeighbours (0x00499DC0)

- Score: **67.1%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp`

## Status line

the original keeps one induction variable (esi = the back index) and four loop-invariant flag bases (BitFlagHelperForPathLinkage + k - 4, built as mov imm; sub esi) with the modulo arguments as lea [esi + k]; ours (and a plain eight-direction loop, a separate direction counter, or a direction-only counter) folds the flag reads into [reg + disp] and makes induction variables for back index + 1..3

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22, source unchanged)

**The original is very likely a plain loop over the eight directions that the compiler unrolled by four**, not
two hand-written passes of four counted in `tile`. A plain `for (direction = 0; direction < 8; direction++)` is
unrolled by four by our compiler as well and gives three of the original's features that the hand-unrolled
source only imitates: the direction matrix based one element in (`[eax-4], [eax], [eax+4], [eax+8]`, with the
offset indexed as `matrix[y][direction]`), the pass counter counting down from 2, and that counter living in
the `tile` parameter's slot (`sub dword ptr [esp+N], 1`).

What no form reproduces: the original has one induction variable (`esi` = the back index) and four flag bases
computed in front of the loop as `mov r, OFFSET flags+k; sub r, esi` (three of them stored and reloaded). Ours
folds the flag address to `[iv + flags+k-4]` and keeps a second induction variable for the modulo arguments.

Measured (unit quick_diff; base: ratio 0.7018, kind 0.7368, delta 13, 141 instructions against 144):

| form | ratio | kind | delta | instructions |
| --- | --- | --- | --- | --- |
| base's two passes plus one walking flag pointer | 0.7338 | 0.8921 | 12 | 134 |
| four walking pointers, back index stepped first | 0.7200 | 0.9164 | 13 | 131 |
| plain 8-loop, `*pFlag` with `pFlag++` and `backIndex++` | 0.58 | 0.9124 | 14 | 130 |

None is taken: all are further from the original's size than the base (6 bytes long).

Also tried, all fold the flag bases: every declaration and step order of one and four walking pointers; `char`,
`short`, unsigned direction (a narrow loop variable is not unrolled at all); invariant pointer locals; an
explicit `flags - backIndex` delta (five pushes, kind 0.56); `do ... while`; `for (...; direction += 4)` with
four written-out blocks (leaves a `cmp`/`jl`); a grid of 80 plain-loop variants (loop variable x flag access x
offset access x modulo operand x step order).

Next: read the compiler's induction-variable pass to find when a per-copy address stays a separate variable
`base - iv` (two readings of `mov ecx, OFFSET; sub ecx, esi`: four pointer induction variables rewritten on the
kept one, or a `sub ecx, 4` whose immediate was replaced by the register holding 4).

## Where the four flag bases come from (2026-12-23, source unchanged; scratch folder `mir`)

Read of the original: `mov esi, 4`, then `mov reg, Flag + k; sub reg, esi` for k = 0..3 and the flag reads
as `[base_k + esi]`. That is an induction variable replaced by another one: the flag address is rewritten
as `(Flag + k - <start of esi>) + esi`, with the start taken from the register, not as the constant 4. The
loop count sits in the dead `tile` slot and one base in the dead `y` slot (stack packing; the source need
not count in `tile`).

Measured (kind / delta / instructions; committed form 0.7368 / 13 / 141, original 144):

- one flag pointer stepped by 4 with `p[0..3]`, or four pointers each stepped by 4: 0.8921 / 12 / 134. The
  pointer stays an induction variable of its own; no bases.
- an `int` (or `uint`) direction counter from 0 stepped by 4 beside the back index, loop still counted in
  `tile`: 0.9164 / 13 / 131, the flag reads fold to `[backIndex + Flag - 4 + k]`. Counted by the direction
  (`direction < 8`): 0.53. `short` / `char` counters: 0.50.
- post-increments behind each direction (pointer and back index, or direction and back index): 0.8714.
- explicit invariant bases (`Flag + k - backIndex` in front of the loop, or `backIndex - first`): folded to
  the committed code.

So every form in which the compiler knows the start value 4 while it replaces the variable folds the
base to a constant. Next: find a start value that is still symbolic at that point (`tuple_dump.py` around
the strength reduction of the 0.9164 form shows where the 4 is substituted).

## The four flag bases (2026-12-24, 67.1, source unchanged; scratch folder `mpl`, about 70 variants)

The original's entry block builds four bases `mov r, OFFSET flags + k` / `sub r, esi` with esi = 4 (the back
index at loop entry) and reads the flags as `movsx edx, byte ptr [base_k + esi]`. So the read is
`(flags + k - backIndexAtEntry)[backIndex]` with the subtraction left to run time.

What reproduces the shape: only the hand-written form with four pointer locals
`flagBase_k = (char const*)flags + k - backIndex` in front of the loop **and** a start value c2 cannot see
(`int backIndex = <a global>`; variant `i2.cpp`: `mov esi, G; sub esi, edi; ... sub ecx, edi`, the four bases in
one register, the parameter home and two locals as in the original). With the literal 4 c2 folds the bases
into `[esi + disp]` every time:

- start value written as `8 / 2`-like expressions, `tile - tile + 4`, `(tile ^ tile) + 4`, `tile * 0 + 4`,
  a pointer difference, an inline function, through the parameters `y` or `tile`, behind vanishing arms (two or
  three, on `tile` or `y`), behind a real early return: all folded (c2 propagates the constant globally).
- a second induction variable for the direction (int, char, short, byte, uint), a flag pointer that steps with
  the loop, `flags[backIndex - start + k]` with a `start` local: folded or other induction variables.

c2 does unroll the plain loop by four itself (`for (dir = 0; dir < 8; dir++)` gives 138 instructions, pass
counter 2, `add r, 0x10`), but its unrolled form never has the bases either: with a known start it folds, with
an opaque start it keeps separate induction variables (`s0.cpp`).

Open question: what makes 4 a non-constant for the optimiser and still `mov esi, 4` in the code. An absolute
linker symbol with the value 4 (`(int)&symbol`) would do it but needs an object file that defines it; not done.
