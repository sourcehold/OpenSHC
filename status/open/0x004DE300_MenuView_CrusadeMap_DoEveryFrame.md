# MenuView_CrusadeMap_DoEveryFrame (0x004DE300)

- Score: **91.4%**
- Source: `src/OpenSHC/UI/MenuViews/CrusadeMap/MenuView_CrusadeMap_DoEveryFrame.cpp`

## Status line

warchest and extreme loops: the original hoists the Pos[i][1] load above the -1200 test into both arms (edx); ours loads it in each arm; register allocation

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
