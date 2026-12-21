# updateGatePassagePathLinkage (0x00499FA0)

- Score: **95.8%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp`

## Status line

Asm differs: the second translation-row lookup is written `half + y` so it is not CSE'd with `row` and the row start is reloaded as in the original; left: the original holds y in ebx (lea edx, [ebx + eax] for the row) and forms the second tile with lea before its loads where ours folds xEnd into the load addresses

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
