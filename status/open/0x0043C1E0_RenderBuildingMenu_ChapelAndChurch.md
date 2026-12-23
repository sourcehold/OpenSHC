# RenderBuildingMenu_ChapelAndChurch (0x0043C1E0)

- Score: **89.9%**
- Source: `src/OpenSHC/UI/BuildingMenus/RenderBuildingMenu_ChapelAndChurch.cpp`

## Status line

wife-type text as a switch (the original's arm order); left: the husband type store is scheduled before the wife's load in the original, and edx/esi naming in that block

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/BuildingMenus/RenderBuildingMenu_ChapelAndChurch.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/BuildingMenus/RenderBuildingMenu_ChapelAndChurch.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/BuildingMenus/RenderBuildingMenu_ChapelAndChurch.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Findings (2026-12-23, source unchanged; scratch folder `me_chapel`)

The original holds the husband's unit ID in edx and the three counters in esi; ours the reverse. Three
identical arms around the husband type assignment move the husband ID to edx, but the wife's type then takes
esi, the counters ecx, later calls take other scratch registers and three instructions go (340 against 343;
unit ratio 0.86 against 0.92). Reading the wife's type first is marginally worse.
