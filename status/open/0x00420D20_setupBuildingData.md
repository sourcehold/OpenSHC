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

## Findings (2026-12-23; scratch folder `me_setup`)

93.0 -> 93.3: the fourth dog's ID is assigned to the `variationIndex` parameter; the original spills it into
that parameter's home, the first three dogs into another slot.

Open: the original stores the dog's ID in front of its UID (`unitRefID`, `unitRefUID`) with the UID copy in ecx;
in that order ours gives the copy eax, so the ID has to stay alive behind the store, and nothing but `break`
follows it. The outpost case sits behind the `ret` in the original: reached through a `goto` to a block
written behind the return it is laid out inline all the same; with its own copy of the tail the function
shrinks to 605 instructions.
