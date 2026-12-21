# findLinkageBasedPathThroughFreeTiles (0x00497B80)

- Score: **99.4%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/findLinkageBasedPathThroughFreeTiles.cpp`

## Status line

One instruction differs: the original stores the asm block's distance local with an immediate 0 while result and target share a zero register, ours stores all three from the register; int, short, long, volatile and three positions of the store measured

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findLinkageBasedPathThroughFreeTiles.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findLinkageBasedPathThroughFreeTiles.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findLinkageBasedPathThroughFreeTiles.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
