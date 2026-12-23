# harassBuildingsWithSiegeAI (0x0053D030)

- Score: **61.0%**
- Source: `src/OpenSHC/Map/Units/UnitsState/harassBuildingsWithSiegeAI.cpp`

## Status line

Asm differs: the wall-target microX is computed before microY as in the original; left: the original keeps the owner in ebp and the unit index in edi (ours the reverse), the search range in edx and the fire-ballista flag in a stack slot (ours the reverse), and the target tile in edi through the wall test; two vanishing tests on the player ID around the targeting type store (61.0)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/harassBuildingsWithSiegeAI.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/harassBuildingsWithSiegeAI.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/harassBuildingsWithSiegeAI.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
