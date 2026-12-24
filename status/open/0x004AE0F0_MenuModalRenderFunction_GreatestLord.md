# MenuModalRenderFunction_GreatestLord (0x004AE0F0)

- Score: **98.7%**
- Source: `src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp`

## Status line

code exact in the unit compile; left: the display rank and the uninitialised count share the slot of the sort rank (esp+0x14) where the original puts them with bestTieBreaker (esp+0x10)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-24)

89.4 -> 98.7, unit compile exact apart from stack slots (`--sbs -s`):

- Name call: the original builds `rowY + nameOffsetY` with `lea edx, [edi + ebx]`; ours added in place into ebx
  (RegAssign preference: the add's first operand, nameOffsetY, was dead). Writing the operands the other way
  round is canonicalised. Fix: three identical arms on `nameOffsetY == K` around the gold load behind the call
  keep nameOffsetY alive (placeOilsmelter lever); the temporary then rotates to edx and every register behind it
  lines up.
- Selection loop: `best = i;` first, then the tie breaker and the value: the tie-breaker load goes to esi and the
  store comes behind `mov edx, ecx` as in the original.

Left: the display rank (wt 4) and count's memory home (the uninitialised read when no table branch runs) are in
the colour of the sort rank and frameWidth (esp+0x14) in ours, in the colour of bestTieBreaker and the entry
pointers (esp+0x10) in the original. Tried without effect (still 5 slot rows): declaration order of bestValue /
bestTieBreaker / count / frameWidth / frameHeight, the display counter or the sort counter declared outside the
loop or renamed, rowY moved. Three arms on `ranking[rank + 1] = ...` (sort rank +2) break the code (delta 1).
`slot_probe.py` lists the elements; the colour each joins is not printed yet (colorElemental 0x10beb760).


## Findings

(none written yet)

### Slot colours traced (2026-12-24, `tools/compiler-internals/colorjoin_probe.py WRAPPER --name MenuModalRenderFunction_GreatestLord`)

The frame is large, so the second pass (no parameter colours) decides. Ours: colour 0 = the three nosym
temporaries + frameHeight + bestTieBreaker (wt 24, esp+0x10); colour 1 = textX; colour 2 = frameWidth, two nosym,
display rank (wt 4), sort rank (wt 3), count, bestValue (wt 21, esp+0x14). The display rank and count try the
newest colour first and join colour 2. For the original's layout they must land in colour 0: the display rank
would do so if it were listed before frameWidth (weight 5, or reaching 4 first) since colour 2 does not exist yet
then; count (wt 1) would still need to be refused by colour 2.

Weight levers tried for the display rank: `++rank` in two / three arms: rank goes to esp+0x10 but the increment
becomes `add [mem], 1` (delta 2); `ranking[rank]` read in arms raises `ranking`, not rank (the index is loaded
once); `if (rank > 1)` in arms: no weight change; `rank = 1;` in two arms in front of the loop: no change, three
arms: code changes.

### Element order and two more probes (2026-12-24)

`ColorStackElements` (plate comment in c2.dll): the element list is built by `AddStackElement` sorted by size
ascending, weight descending, ties by the position of the **last reference**. That is why frameWidth (last
reference at the black box) comes before the display rank (last reference at the loop end) at weight 4; the
display rank cannot come first by its own last reference.

- Three-arm tests on frameWidth / frameHeight after the display loop (to move their last reference behind the
  display rank's): around the renderTextToScreen or renderGM calls the arms do not merge (frame +8, ratio
  0.73-0.86); around an `isSingleLineMode = TRUE` store frameWidth gets esi (18 rows, one store more).
- One `rank` variable for the sort and the display loop (declared at any of three places): the display rank
  rows become the original's, but the sort rank moves with it to esp+0x10 (6 rows, ratio 0.9844 against
  0.9866). The original has two variables.
- Display loop spellings (2026-12-24): `rank != 1`, `rank >= 2`, `rank <= 8`, `rank++`, `rank += 1`,
  `*(ranking + rank)`, rank declared in front of the loop (with or without the init there): the slots stay at
  esp+0x14 (the first three also change the compare).

### Display rank done, count left (2026-12-24, 98.7 -> 99.6)

The stack weight is a reference count: `rank == 7654321` in place of the second `nameOffsetY` test of the gold
arms (the arms still merge, the tests vanish, no code changes) gives the display rank weight 5, so it is coloured
before frameWidth opens colour 2 and joins colour 0 with bestTieBreaker (esp+0x10), as in the original
(`colorjoin_probe.py`: `rank wt=5 REJ 1 JOIN 0`). Left: `count` (weight 1) joins colour 2. It would need weight
5 the same way, but `count` tests in the display loop's arms keep count alive through that loop and change the
code (delta 10+, one to four arms). `column < width - 48` (W2) drops frameWidth from the element list without a
code change; colour 2 is then opened by a weight 4 temporary instead.

Count: the weight counts references to the memory home after allocation (the display rank lives in memory in
its loop, so its test counts; count is in ebx everywhere but the one uninitialised load, so count tests in the
sort loop's arms leave it at weight 1). Its home has no definition, so it interferes with nothing and joins the
newest colour; it would have to be listed before textX opens colour 1. Tried: arms with count tests or global
tests around the dead-player stores of the three sort-by blocks and around `++count` (arms do not merge, code
changes), `best < 0 || count == 1234567` (two instructions more).

The one row left is count's uninitialised load (`mov ebx, [esp + 0x10]` in the original, 0x14 here). Element list
(`colorjoin_probe.py` on the v_ file): three weight-6 temporaries join colour 0, textX (6) opens colour 1, the
display rank (5) joins colour 0, frameWidth opens colour 2, count (1) joins colour 2. For colour 0 count needs
weight 6 with a later last reference than textX, or a defined home that interferes with colours 1 and 2.
count is memory-resident only while uninitialised: three arms with count tests around `entries[i].player = 0`
in the init loop (count declared in front, two or three tests) do not merge (159 rows); arms around a separate
`entries[9].player = 0` behind the loop move count from ebx to edi and add a load (scratch folder `gl3`).

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

textX and/or frameWidth written inline (`x + 58`, `width - 48`, scratch folder `gl5`) to drop their stack colours:
the code changes (446 instructions, delta 22 / 6 / 28 for textX / frameWidth / both). Not usable.

Name-call `lea edx, [edi + ebx]` (ours `[ebx + edi]`): three identical arms with tests on height or width around each
one-line statement (scratch folder `gl6`, 78 variants) never flip the operand order (1 `lea` row at best, as now).

### lea operand order = candidate numbers (2026-12-24, 99.6 -> 99.8)

`color_probe.py --uses-full`: already at codegen the add is `lea t, [c137(nameOffsetY) + c12c(rowY)]` (source
`rowY + nameOffsetY`): of two candidates the higher number is the base. Candidates are numbered by first appearance,
so `int nameOffsetY = 0;` in front of `int rowY = ...` (reset in the loop as before) gives rowY the higher number
and `lea edx, [edi + ebx]` as in the original. Left: count's uninitialised load (esp+0x10 / 0x14).

Count tests before count is set (count declared at the top, arms around each statement before the sort, scratch
folders `gl7`, `gl8`): identical code only for the init loops, the frame start, `entries[i].player = 0` and the first
`count = 0`; only arms around that `count = 0` raise the weight, and only to 2 (`colorjoin_probe.py`, more tests or all
three `count = 0` change the code). It needs about 6 to be listed before textX.

Read-write barrier sweep (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement, scratch folder `rwb`): none above 0.9978 (with stack offsets).
