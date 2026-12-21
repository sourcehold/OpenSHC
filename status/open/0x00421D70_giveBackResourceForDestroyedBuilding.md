# giveBackResourceForDestroyedBuilding (0x00421D70)

- Score: **92.7%**
- Source: `src/OpenSHC/Map/Buildings/BuildingsState/giveBackResourceForDestroyedBuilding.cpp`

## Status line

building branch: same instructions in the same order, but the original holds the address of the building type in ecx and spills the iron and pitch shares, ours spills that address and holds the wood share in ecx

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/giveBackResourceForDestroyedBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/giveBackResourceForDestroyedBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/BuildingsState/giveBackResourceForDestroyedBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   343 jne      ->   347 mov edx, dword ptr [esp+N]         ours   344 ->   348 push ebp                           src 147
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
