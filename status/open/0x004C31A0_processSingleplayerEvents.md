# processSingleplayerEvents (0x004C31A0)

- Score: **71.6%**
- Source: `src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp`

## Status line

condition loop: local_a0 takes ebx and this moves to edx where the original keeps this in ebx and local_a0 on the stack; resource sums of conditions 5/6/7 use imul 0x39f4 where the original uses imul 0xe7d with [r*4]; case 8's met block is cross-jumped; event repeat blocks subtract 12 from the month in memory where the original keeps it in a register

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/processSingleplayerEvents.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
