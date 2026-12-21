# mirrorPathLinkageToNeighbours (0x00499DC0)

- Score: **67.1%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp`

## Status line

the original keeps one induction variable (esi = the back index) and four loop-invariant flag bases (BitFlagHelperForPathLinkage + k - 4, built as mov imm; sub esi) with the modulo arguments as lea [esi + k]; ours (and a plain eight-direction loop, a separate direction counter, or a direction-only counter) folds the flag reads into [reg + disp] and makes induction variables for back index + 1..3

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/mirrorPathLinkageToNeighbours.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
