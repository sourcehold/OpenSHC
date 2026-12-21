# processEntityHitBuildingOrUnit (0x00407190)

- Score: **90.9%**
- Source: `src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp`

## Status line

brazier building load: the original keeps building short (movzx ecx; test cx, cx; movsx ecx, cx), ours as int loads with movsx and swaps tile/building registers, but the short form costs the round-robin pick that keeps the brazier height arms apart; mov eax, edi / mov edi, ebx shuffle in the two debris loops; register rotation in the gate-house loop

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
