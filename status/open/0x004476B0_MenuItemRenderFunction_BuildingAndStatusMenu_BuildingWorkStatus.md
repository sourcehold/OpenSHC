# MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus (0x004476B0)

- Score: **97.5%**
- Source: `src/OpenSHC/UI/MenuItems/BuildingAndStatusPanel/MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus.cpp`

## Status line

Size-exact and equal instruction for instruction; match-driven: the employee count and the flag in three identical arms of two arbitrary tests (employees then outranks needed, 24 against 18, and takes eax). Left: six early exits jump to the exit copy at the end of the function, the original's jump to a copy in the middle

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/BuildingAndStatusPanel/MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/BuildingAndStatusPanel/MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/BuildingAndStatusPanel/MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22, looked at, not changed)

One cause (see the status line): `needed` (key 18) is served before `employees` (key 16), so it takes eax and
`employees` edx; the original has them the other way round. With that swap both `needed` arms use the same
registers for ButtonX / ButtonY and the compiler head-merges those loads too (delta 4, 16 bytes short).

Tried, same code or worse: the first test comparing the needed field with `employees` instead of 0; `needed`
as `short const`, as `int const` (worse), declared inside the `if` (worse); `!employees` / `if (needed)`;
`needed + 4` re-read from the field; `pressure_search.py --auto --target "employees=eax,needed=edx"` (12
rewrites, no hit).

Idea: `employees` loses key in the blocks it only crosses (the six early-return tests). A form in which those
tests reference it, or in which `needed` has one reference less at allocation time, would flip the two.

## Second look (2026-12-22, not changed): the key arithmetic

`color_probe.py <unit wrapper> --name ... --spill`, summed per block (N = candidates referenced in the block):

| block | employees | needed |
|---|---|---|
| load + first test (N 5) | +20 | |
| nine early-return tests it only crosses | -16 | |
| `needed` load + test (N 3) | -3 | +12 |
| `if (employees == 0)` (N 2: employees, the 0) | +4 | -2 |
| arm with `needed + 4` (N 4) | | +8 |
| loop count (N 4) | +8 | |
| total | 16 | 18 |

Everything else follows from employees getting eax: with that, the two arms load ButtonY / ButtonX into
different registers and only the four constant pushes are head-merged, as in the original. Forms that flip the
two all give the original's arms and differ elsewhere:

| form | employees / needed | what else changes |
|---|---|---|
| `employees == field && employees == 0` (field compare first) | 26 / 18 | compare order, esi used (270 instructions) |
| one call with `employees == 0 ? 3 : needed + 4` (or a local index) | 16 / 14 | the call is not duplicated (255) |
| the `employees == 0` arm, or only its test, in identical arms of an arbitrary test | 19 / 17 | arms with a branch are not merged back (273-289) |
| `count = employees` in identical arms before the loop | 19 / 18 | count takes edi, the loop counter edx (269) |

No effect: `field == employees` after the `employees == 0` test in any spelling (the known value is folded in
before allocation; the register in the final `cmp [field], ax` comes from a late rewrite, in ours as well).

The cheapest route by the numbers: one more candidate referenced in the `if (employees == 0)` block (N 3 gives
18 against 17). In the original's final code the four constant pushes sit in exactly that block; if they were
there before allocation the keys would be the original's. In ours they are in the arms until the late head
merge (`tuple_dump.py --at final`). No source form found that puts them there early.

## Third look (2026-12-22: 84.6 -> 97.5, size-exact, 265 instructions equal)

`employees = ...; noPeasantWalking = TRUE;` in three identical arms of two arbitrary tests
(`spriteID > 7`, `renderColorPlayerID > 6` of the selected building). Each arm is a block of its own when the
key is computed, so `employees` has three definitions: key 24 against 18 for `needed`. MSVC merges the arms and
deletes both tests after allocation.

- Two arms are not enough (key stays 16).
- The two tests must be memory compares of different fields: one value tested twice is loaded into a register
  and that `mov` stays behind after the merge.
- The first test must be on a field of the selected building, so that the building's offset is computed once
  in front of the arms. With an unrelated global it is computed per arm, its key rises to 104 and every register
  shifts.
- The test constants must not be used elsewhere in the function: a constant counts in a block's N where its
  candidate is live (`syncStatus > 4` made the 4 live from the top and lifted `needed` to 20).

Did not work: duplicating one of the call arms (the copies get different scratch registers and are not merged
back), a `DAT_ButtonX` local in front of the `employees == 0` test (takes a register, `needed` goes to esi).

## Still open

Six early exits jump to another copy of the exit block. The original's are at about +0x19c (the last two are
backward jumps, `jle -0x35` and `jge -0xac`); ours all go forward to the exit at the end. `quick_diff --targets`
does not show it (both copies hold the same instructions); `-d` does.
