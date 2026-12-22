# MenuView_CrusadeMap_DoEveryFrame (0x004DE300)

- Score: **99.3%**
- Source: `src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp`

## Status line

Size-exact, counts and kinds equal, the original's registers; the completed text's coordinates and the trail name's arguments are named locals (they take no step of the scratch register rotation). Left: eight lea in the three progress blocks have base and index swapped

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
