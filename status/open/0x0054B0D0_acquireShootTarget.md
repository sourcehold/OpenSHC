# acquireShootTarget (0x0054B0D0)

- Score: **86.6%**
- Source: `src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp`

## Status line

(counted: 84.2 as built since its xyAreValid calls go through a /alternatename alias, 76.4 before: its unit has xyAreValid's body for the members that inline it) 86.6 with OPENSHC_FUNCTION_VISIBILITY_UNITS on, asm differs: the prologue's owner / score registers, the entity type's register, a few load orders and the 16-bit wall micro coordinates (76.4% without: there LTCG sees xyAreValid, which the original has in another unit, and ebp holds a zero where the original keeps it in edx and gives ebp the targeting type's address)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/acquireShootTarget.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
