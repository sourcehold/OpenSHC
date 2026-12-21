# loadMap (0x004C62C0)

- Score: **98.5%**
- Source: `src/OpenSHC/Map/MapPropertiesState/loadMap.cpp`

## Status line

Asm differs: the playerSlotID restore takes eax and is scheduled ahead of the hintRevealed[4..7] store, the original loads hintRevealed[4..7] into eax first and the slot ID into ecx; restore statement orders measured, none moves it

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/loadMap.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/loadMap.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/loadMap.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
