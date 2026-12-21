# findAppropriateGridLocationForBuilding (0x004EEE10)

- Score: **99.3%**
- Source: `src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp`

## Status line

loop-head reload order

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
