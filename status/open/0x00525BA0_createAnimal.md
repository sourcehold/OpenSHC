# createAnimal (0x00525BA0)

- Score: **96.5%**
- Source: `src/OpenSHC/Map/Units/TribesState/createAnimal.cpp`

## Status line

96.5 at best TU symbol count (shift_sweep), 96.1 as built: main's EntityLogicalStateShort typedef in Entity.hpp shifts the symbol numbering and swaps the x/y reloads at the spawn loop; no shift reaches 100

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/createAnimal.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/createAnimal.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/createAnimal.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
