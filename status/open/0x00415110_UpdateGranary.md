# UpdateGranary (0x00415110)

- Score: **85.9%**
- Source: `src/OpenSHC/Map/Buildings/UpdateGranary.cpp`

## Status line

Asm differs: the start-food blocks match (bread and the end of the cheese block in two identical arms that the compiler merges after register allocation, which gives the constant 1 its register); left, 52 bytes short: the pile loop keeps a generic second foodType chain in the original that ours threads away, a scaled index in the ally check, and the order of the stack slots. See status/open/0x00415110_UpdateGranary.md

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateGranary.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateGranary.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateGranary.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21, second pass: 59.6 -> 85.9 in the build, 0.96 quick_diff ratio in the unit)

The start-food blocks now match the original instruction for instruction. What did it:

- **Identical arms that the compiler merges after register allocation.** The bread block is written twice, in the
  two arms of `if (owner > 4) ... else ...`, and so are the last two statements of the cheese block (countdown
  and `resourceGiven = TRUE`). c2 merges the arms again and deletes the test (FgDoLateFlowOpts), but the
  allocator has already counted the constant 1 twice in those places. That gives the 1 one live piece with
  enough benefit to take ebx from the middle of the cheese block on, which leaves no register for the meat and
  apple amounts (re-read after the call) and for `owner` (stack slot): the original's code.
- The test must be a range test on a register value (`owner > 4`). Nothing of it is left in the output, so the
  original's condition cannot be recovered.
- Statement order per block (C current += 1, S start -= 1, B building += 1, D countdown, G resourceGiven):
  bread `[C S B D G]` in the arms, cheese `S C B [D G]`, meat and apples `C S B D G` plain.
- The countdown block: `buildingIsVisuallyActive = 1` before `resourceRelatedCountDown -= 1` keeps -1 in ecx for
  both of its uses (0.9216 -> 0.9635).

How the forms were searched: scratch generator `spec.py BASE OUT SPEC1..SPEC4` (specs like `[CSBDG]`, `SCB[DG]`;
`[..]` two arms, `{..}` three), scored inside the unit with size. Results worth remembering:

| bread | cheese | ratio | kind | size |
|---|---|---|---|---|
| plain | plain | 0.692 | 0.917 | 1438 |
| `[CBSDG]` | `[CBSDG]` | 0.708 | 0.943 | 1451 |
| `[CBSDG]` | `S[CBDG]` | 0.708 | 0.957 | 1448 |
| `[CBSDG]` | `SCB[DG]` | 0.916 | 0.957 | 1448 |
| `[CSBDG]` | `SCB[DG]` | 0.922 | 0.957 | 1448 |
| `{CBSDG}` (three arms) | `SCB[DG]` | 0.918 | 0.956 | 1450 |

Duplicating only one of the two blocks, or the meat / apple blocks, changes nothing or makes it worse.

## Still open (52 bytes: 1448 against 1500)

1. **The pile loop's two `foodType` chains** (source: the clamp chain and the `bread -= amount; sprite = ...`
   chain). `quick_diff.py --targets` shows it: in the original every `jle` of a clamp (`amount <= 32`) and the
   last `jne` land on the start of a generic second chain (`cmp ecx, 1; jne; ...`), and only the clamped path
   runs straight into a copy of its action. Ours threads both paths, so the generic chain (17 instructions) and
   `mov ecx, 4` are gone. Tried, all identical to the committed form or worse: `?:` and min-style clamps, the
   clamp chain with `&&`, separate `if`s instead of `else if` for either chain, a `switch` for the first, the
   second (no threading at all, but a jump table) or both, one `switch` with clamp and action per case.
   Idea: the original's second chain is reached by an edge our compile does not have; look for a form where the
   clamp's false edge passes a block that is removed late (an `else` arm with something merged away).
2. `cmp dword ptr [eax*4 + G], ecx` in the original against `add eax, eax; add eax, eax; cmp [eax + G]` in the
   ally check (`currentPlayerFullIDArray[...] == -1 && currentAIArray[...] != 0`).
3. The order of the zero stores to the stack slots at the top (slot assignment of owner against the food
   locals).

## Tried in the first pass, no effect (kept for the record)

- `*(int volatile*)&start` reads in the meat and apple tests.
- A named `int amount = 1`, `+= sprite`, `resourceGiven = TRUE` first, `+= resourceGiven`: the constant is
  propagated, same code.
- `owner` declared inside the `if`.
- `pressure_search.py --auto --target "owner=mem,#1=ebx"`: 222 rewrites, 0 hits (it has no rewrite that
  duplicates arms).
- All 64 unit paddings give the same code.
