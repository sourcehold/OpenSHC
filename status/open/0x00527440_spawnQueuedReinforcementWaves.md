# spawnQueuedReinforcementWaves (0x00527440)

- Score: **95.7%**
- Source: `src/OpenSHC/Map/Units/TribesState/spawnQueuedReinforcementWaves.cpp`

## Status line

structure matches; prologue push order and the solitary flag cleared from esi where the original uses ebx (zero-constant register split)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/spawnQueuedReinforcementWaves.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/spawnQueuedReinforcementWaves.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/spawnQueuedReinforcementWaves.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
