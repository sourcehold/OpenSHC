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
