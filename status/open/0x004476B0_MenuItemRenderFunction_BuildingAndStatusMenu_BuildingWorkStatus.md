# MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus (0x004476B0)

- Score: **84.6%**
- Source: `src/OpenSHC/UI/MenuItems/BuildingAndStatusPanel/MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus.cpp`

## Status line

needed gets a higher colouring key than employees (18 vs 16) and takes eax, so employees/needed swap eax/edx; with equal registers in both needed arms the ButtonX/ButtonY loads are head-merged (delta 4)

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

