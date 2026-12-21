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

## Findings

(none written yet)
