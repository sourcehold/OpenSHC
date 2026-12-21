# UpdateBatteringRamBuilding (0x00420120)

- Score: **77.0%**
- Source: `src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp`
- Best raw score kept in `status/best-raw/0x00420120_UpdateBatteringRamBuilding.cpp` (see its header and README.md there)

## Status line

Register allocation differs (counted: 73.8 since the result-tile local, structurally closer: kind 0.944 -> 0.955, delta 7 -> 5; the 77.0 source is kept in status/best-raw): the tile local gives the original's 16-bit height temp and the zero rematerialised after it, but i still takes ebx where the original keeps the zero there across the worker loop and spills i; the same at all 64 TU symbol counts (real_shift_sweep), so not the binning

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
