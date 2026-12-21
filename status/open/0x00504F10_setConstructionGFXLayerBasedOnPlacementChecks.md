# setConstructionGFXLayerBasedOnPlacementChecks (0x00504F10)

- Score: **87.4%**
- Source: `src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp`

## Status line

87.4 with OPENSHC_FUNCTION_VISIBILITY_UNITS on, asm differs (65.7% without in a narrow build, where main reads 52.7 because that build's LTCG merges the repeated convertCommandBuildingTypeToBuildingType calls): the common loop keeps tile in ebx and spills rotation where the original does the reverse, and the keep sections' second outbuilding adds x where the original reloads originX, so the locals sit as i, originY, originX instead of originX, i, originY

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/setConstructionGFXLayerBasedOnPlacementChecks.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   591 je       ->   603 mov eax, dword ptr [esi + G]       ours   593 ->   605 mov edx, dword ptr [esi + G]       src 325
target  orig   892 je       ->   894 add ebp, dword ptr [G]             ours   893 ->   895 mov edx, dword ptr [G]             src 604
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
