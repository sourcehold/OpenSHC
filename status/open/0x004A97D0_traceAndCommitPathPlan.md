# traceAndCommitPathPlan (0x004A97D0)

- Score: **74.8%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp`

## Status line

curY volatile (the original keeps it in memory); the mode 3 branch compares the next building and the walkable flag with the building local as the original does (27 differing rows, was 41; delta 3 both ways); kind 0.9879, 205 of 208 instructions. Left: the building local takes edi where the original has it in eax, so the constant 0x100 has no register (three instructions short); the linkage byte test loads the tile's byte as in the original (dir numbered in front of tileUnk)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/traceAndCommitPathPlan.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22, source unchanged)

Root cause, from `color_probe.py` and `reg_scores.py --whycost`:

1. `building` (the building at the next tile, key 80, two references) is a first-round candidate and takes
   **edi**: its legal set is eax, ebx, ebp, edi, and eax costs 1 (`PREF +1 by isWalkableArea`, which is a copy
   of `logic`, coloured eax).
2. With edi gone, the constant 0x100 is legal only in ebp, `isClimbable` takes ebp, and 0x100 never gets a
   register. The original has `building` in **eax** and 0x100 in edi (`mov edi, 0x100; and eax, edi`, both
   `test [n*4+logic], edi`, and a reload block on the loop's back edge).
3. The `cmp word [n], di` / `cmp [isWalkableArea], edi` of ours are a late rewrite onto a register known to be
   zero; at allocation time they compare with the constant 0 whatever the source says.

One structural trade, not taken (raw lower, delta equal): in the `param_5 == 3` branch,
`BuildingLayer[n] != 0` for `!= building`. It gives the original's whole 0x100 handling and the sixth `jmp`,
but the `building` load folds into the compare (three instructions of another kind) and `dir` / `n` swap
ecx / edx (ratio 0.7536 against 0.8107, kind 0.9614 against 0.9563, delta 4 both).

Tried without effect: every declaration position and spelling of `building`, `n`, `logic` and
`isWalkableArea`; `short building` (worse); volatile reads (extra instructions); `curY` with a dead
address-taking in place of volatile (dropped by the compiler, `curY` takes ebp); `pathPlanIndex++` in both arms.

Next: a form that keeps `building` a two-reference candidate and gives it eax in the first round (an eax
affinity of its own, or an edi charge that `high` and `d` do not see). The constant 1 in edi
(`mov edi, 1; add ecx, edi`) then needs its three-use piece to have a benefit above 0.

## Structure-first pass (2026-12-22: 64.2 -> 69.8; kind 0.9563 -> 0.9928, delta 4 -> 3, 207 of 208 instructions)

Ranked by delta, then kind; register swaps ignored. On top of the literal 0 in the second building compare
(which gives the 0x100 its register and the sixth `jmp`):

1. **The constant 1 in edi.** `pathWallTileCount++` written in both arms
   (`if (building == 0) count++; else if (gatehouse == 0) count++;`). The piece {`dir++`, count++, index++}
   already had edi as its only legal register but benefit 0; one more use at allocation time gets it coloured
   and the two increments merge back. `pathPlanIndex++` in both arms does not work (`this` takes ebp): pick a
   duplicate that adds no reference to `this` or another callee-saved contender.
2. **Prologue.** Declaration order `curY, tileUnk, distance, start, next = 0, generation,
   pathWallTileCount = 0`: distance is loaded before generation and the zero is the original's `xor ecx, ecx`.
3. **Block after the inner loop.** `yOffset` and `nextLogic` read into locals in front of `curY += yOffset`,
   `building` declared inside the first logic test.

## Still open (after this pass)

1. `building` in mode 3: the original has `movsx eax, word [BuildingLayer + tile*2]; test eax, eax`, then
   `cmp word [n], ax` and `cmp [isWalkableArea], eax`; ours three compares with 0. With `!= building` the load
   is there but `building` takes edi and the 0x100 loses its register: at its pick eax costs +1 (the copy
   preference of isWalkableArea, which is what correctly puts dir in ecx, n in edx, d and high in edi), ebp and
   edi cost 0. It needs eax by an affinity of its own, a byte-register constraint, or ebp and edi made illegal.
2. `test byte [dir + BitFlag], dl` against `test al, byte [tile + PathLinkage]`: which operand of the byte test
   is loaded; no spelling changes it.

Tried, no effect: every spelling and scope of `building` (shared variable, casts, `||`, no local, `& building`);
`switch` on it, `(uint)building > 0`, volatile short (other instructions); isWalkableArea as the reused
parameter, volatile or address-taken (`this` takes ebp); the `best` update or the commit arm in identical arms;
`dir++` out of the `for` header.

Seen: a local narrowed to a byte test (`test cl, 1`) is limited to eax / ecx / edx / ebx; copy preferences were
only seen for single-definition copies.

## The mode 3 branch written with `building` (2026-12-23, 69.8, source unchanged; scratch folder `tcp2`)

The original's mode 3 branch is `movsx eax, [BuildingLayer + tile*2]; test eax, eax; jne; cmp word
[BuildingLayer + n*2], ax; jne; cmp [isWalkableArea], eax`: the next building and isWalkableArea are both
compared with `building`, not with 0. Written that way (`!= building`, `== (uint)building`, variant `c.cpp`)
dir is in ecx and n in edx through the whole direction loop as in the original (ratio 0.80 -> 0.88, 27 rows
against 41), but `building` is then a first-round candidate (key 80) and takes edi, so the constant 0x100
(key -294) has no register: 205 instructions against 208, kind 0.9879 against 0.9928. Not committed.

Without effect on that form: the building read in front of n, as `short`, `uint`, non-const, with a cast,
n formed in two statements, `if (building)`; three arms on `best` around the isWalkableArea assignment (to
raise the 0x100); arms on seven other variables are worse.

Which operand of the linkage test is loaded (`mov dl, [PathLinkageLayer + tile]; test [flags + dir], dl` in
the original, the flag byte in ours) does not follow the operand order in the source.

Needed: `building` in eax (a later round) with 0x100 served edi before it.

## Mode 3 compared with the building local (2026-12-24, 69.8 -> 72.9)

`BuildingLayer[n] != building` and `isWalkableArea == building` (the original's `cmp word [n*2+G], ax` and
`cmp [esp+N], eax` behind `test eax, eax`): raw 72.9, 27 differing rows against 41, the dir / n registers are
the original's. Delta stays 3 (now `mov 54/52, jmp 6/5`, before `cmp, movsx, test`), kind 0.9928 -> 0.9879,
205 instructions against 207 of 208: `building` takes edi and the constant 0x100 is an immediate again.
Taken for the rows and the raw score at equal delta.

The original has `building` in eax, loaded behind the direction offset read
(`mov edx, [eax*4+G]; movsx eax, [esi*2+G]; add edx, esi`); ours loads it into edi in front of the `lea`.

Tried on this form, no effect (scratch `tcp3`): type of the local (int, short, const or not), casts on either
compare (32 combinations, same code); the offset read, the building read and `n += tileUnk` in five statement
orders; two and three vanishing arms on the three statements in front of the direction loop with six test
variables (to raise the 0x100 constant above `building`): all more rows.

## Why `building` takes edi (2026-12-24, 72.9, source unchanged)

Two facts from the compiler:

- c2 substitutes a register known to be zero for a literal 0: with `if (building != 0) continue;` in front,
  `BuildingLayer[n] != 0` and `isWalkableArea == 0` compile to `cmp word [..], reg` / `cmp [..], reg` as long
  as `building` has a second use that keeps it in a register (variants `g1`-`g4`: literal zeros behind two or
  three vanishing arms on `building`, same code as the committed form). So the original source may well have
  literal zeros there.
- `reg_scores.py --whycost building`: when `building` is served, eax carries a cost of 1 ("PREF +1 by
  isWalkableArea": the still uncoloured `isWalkableArea` wants eax through its copy from `logic`), edi and ebp
  cost 0, ebx is pinned by `best`. ChoosePhysReg takes the cheapest legal register in the order eax ecx edx
  esi edi ebx ebp, so edi wins over eax by that one point. In the original eax wins, so either edi was already
  taken there (the 0x100 constant) or `isWalkableArea` no longer charged eax.

Tried against that, all worse or the same (scratch `tcp3`, `mem/tcp`):
`isWalkableArea` with a memory home or volatile (the whole allocation turns, ratio 0.60); its definition
through a second layer read or in two statements (same code); three and five vanishing arms on
`isWalkableArea` or `isClimbable` around ten statements of the direction loop (to serve them before
`building`; keys move by about 8 per reference, `isClimbable` -60 -> -48, far from `building`'s 80; 46 or
more differing rows against 27); one shared scratch local for `building` and the height or the distance
(c2 splits it again, same code); the wall mask through the opaque constant (same code).

## The linkage byte test's operands (2026-12-24, 72.9 -> 74.8)

c2 orders the operands of an associative tree by a hash of the front-end symbol number (FactCanonSort, see
the renderGmOverlayBuilding note and the memory note on operand order). A local gets its number at its first
initialisation. `int dir = 0;` declared at the top, in front of `tileUnk`, and the loop as
`for (dir = 0; ...)`: the test now loads `PathLinkageLayer[tileUnk]` and tests the flag table in memory
(`mov dl, [esi+G]; test [ecx+G], dl`), as the original does in all three modes. The declaration without the
`= 0`, or placed behind `tileUnk`, changes nothing; padding locals in front of `tileUnk` neither.

## Symbol padding at the function top: no effect (2026-12-24)

1 to 40, 64, 128, 256, 512, 720 and 1024 dead zero-initialised locals at the top of the function (unit
compile): same code at every count, or slightly worse at the large counts. Declaring single locals zeroed at
the top (`hoistsweep.sh`) or adding a zero initialiser to one declaration (`initsweep.sh`) found nothing
beyond what is committed.
