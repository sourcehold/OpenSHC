# sortAttackInfoTribeIDArrayBasedOn (0x00518380)

- Score: **94.5%**
- Source: `src/OpenSHC/Map/Units/TroopValueState/sortAttackInfoTribeIDArrayBasedOn.cpp`

## Status line

the original keeps the sort index in edi and the next tribe ID in ebp (ours swaps the two) and loads tribeSizeSumLimit into esi before the last loop (ours compares against its stack slot)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TroopValueState/sortAttackInfoTribeIDArrayBasedOn.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TroopValueState/sortAttackInfoTribeIDArrayBasedOn.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TroopValueState/sortAttackInfoTribeIDArrayBasedOn.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
