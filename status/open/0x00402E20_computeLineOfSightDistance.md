# computeLineOfSightDistance (0x00402E20)

- Score: **61.1%**
- Source: `src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp`

## Status line

register allocation: the original never enregisters height (adds 10 in its parameter slot) and keeps clearance in ebp, x in esi and this in ecx through the prologue; ours gives height ebp/ebx in every stepping loop, which shifts clearance, x and the step values and changes the tail merging of the two height-check arms in each loop

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
