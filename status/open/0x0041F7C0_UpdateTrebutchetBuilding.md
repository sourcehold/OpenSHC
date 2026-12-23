# UpdateTrebutchetBuilding (0x0041F7C0)

- Score: **78.8%**
- Source: `src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp`

## Status line

Register allocation differs; the same at all 64 TU symbol counts (real_shift_sweep), so not the binning; vanishing tests found by the sweep (74.7); vanishing tests found by the sweep (78.8)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
