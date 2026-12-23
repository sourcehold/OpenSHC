# UpdateTrebutchetBuilding (0x0041F7C0)

- Score: **78.8%**
- Source: `src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp`
- Best raw score kept in `status/best-raw/0x0041F7C0_UpdateTrebutchetBuilding.cpp` (see its header and README.md there)

## Status line

(counted: 78.3 since the crew counter has a memory home: 276 instructions as the original (was 274), delta 6 -> 2, kind 0.9418 -> 0.9529, the constant zero keeps ebx through the crew loop as in the original; the 78.8% source is kept in status/best-raw); left: the unit ID is spilled where the original keeps it in ebp, the crew counter's register piece is ebp (ecx in the original), and the last loop counts in a register where the original counts in its stack slot

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
