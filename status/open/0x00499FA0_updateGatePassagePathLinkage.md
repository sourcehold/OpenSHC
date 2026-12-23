# updateGatePassagePathLinkage (0x00499FA0)

- Score: **95.8%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/updateGatePassagePathLinkage.cpp`
- Best raw score kept in `status/best-raw/0x00499FA0_updateGatePassagePathLinkage.cpp` (see its header and README.md there)

## Status line

(counted: 95.1 since y is kept alive past the row sum by two vanishing tests, which forms the row with lea in its own register as in the original: delta 4 -> 2, kind 0.9792 -> 0.9861; the 95.8% source is kept in status/best-raw) the second translation-row lookup is written half + y so it is not CSE'd with row and the row start is reloaded as in the original; left: y is in ebp (original ebx) with the lea operands the other way round, and the original forms the second tile with lea before its loads where ours folds xEnd into the load addresses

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

## Liveness lever tried (2026-12-23, source unchanged; scratch folder `me_gate`)

The original keeps y in ebx behind the row sum (`movsx ebx; lea edx, [ebx + eax]`) and forms the second tile
with `lea eax, [edx + edi]` in front of its two height loads; ours adds in place both times. Two vanishing
tests on y in front of three arms holding `xEnd = size + x` give the first `lea` but move the blocked flag and
the first height into other registers (145 instructions); the same on xEnd behind the second tile changes
nothing there. Neither taken.
