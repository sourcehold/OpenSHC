# stopUnitIfNextToTarget (0x00534240)

- Score: **70.3%**
- Source: `src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp`
- Best raw score kept in `status/best-raw/0x00534240_stopUnitIfNextToTarget.cpp` (see its header and README.md there)

## Status line

Asm differs (counted: 56.6 since the shared flag, which is structurally closer: kind 0.950 -> 0.955, delta 4 -> 1; the 70.3 source is kept in status/best-raw). One flag for both searches gives the original's zero register (ebx: the first direction counter, also the 0 for the target and large-unit tests and the flag store); left: registers permuted (original _unitTile esi, unit pointer edi, direction ebx, _targetTile ebp; ours ebp, ebx, esi, edi) and the second search spills the unit's y where ours spills _targetTile; operand order, int/uint and declaration order of the locals measured identical

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
