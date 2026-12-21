# useTerrainHeightBrush (0x00502680)

- Score: **76.4%**
- Source: `src/OpenSHC/Map/TileMapState/useTerrainHeightBrush.cpp`
- Best raw score kept in `status/best-raw/0x00502680_useTerrainHeightBrush.cpp` (see its header and README.md there)

## Status line

76.4 with OPENSHC_FUNCTION_VISIBILITY_UNITS on, asm differs (62.7% without) (counted: 76.2 since the zero-test-first scale ratio, structurally closer: kind 0.770 -> 0.638, delta 7 -> 4; the 76.4% source is kept in status/best-raw)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/useTerrainHeightBrush.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/useTerrainHeightBrush.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/useTerrainHeightBrush.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
