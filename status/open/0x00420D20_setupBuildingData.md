# setupBuildingData (0x00420D20)

- Score: **93.3%**
- Source: `src/OpenSHC/Map/Buildings/BuildingsState/setupBuildingData.cpp`

## Status line

outpost case kept inline (the original outlines it after the return); the fourth dog's ID is in the variation parameter's slot as in the original, but its two reference stores are in the other order (ID first in the original, with the UID copy in ecx); the rest is jump displacements

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/setupBuildingData.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/setupBuildingData.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/setupBuildingData.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
