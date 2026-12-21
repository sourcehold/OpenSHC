# predictUnitInterceptPosition (0x00521500)

- Score: **96.3%**
- Source: `src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp`
- Best raw score kept in `status/best-raw/0x00521500_predictUnitInterceptPosition.cpp` (see its header and README.md there)

## Status line

Reimplemented (counted: 88.3 since the unit's tribe ID is an int local read after the target speed, the original's single movsx load; size-exact: 544 bytes as the original (was 546), 162/162 instructions, delta 1 -> 0, kind 0.9908 -> 0.9753; the 96.3% source is kept in status/best-raw); left: the tribe ID and the target speed swap esi and edx, which moves the later loads with them (auto search toward unitTribeID=esi,targetSpeed=edx: nothing)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/predictUnitInterceptPosition.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    33 jg       ->    35 add ecx, ecx                       ours    33 ->    35 movsx edx, word ptr [eax + G]      src 32
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
