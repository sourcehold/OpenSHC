# giveTribeAnInstruction (0x00527C80)

- Score: **66.3%**
- Source: `src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp`

## Status line

frame 0x20 vs 0x1c: the disband price packs into id's home instead of tribeID's, and the id copy and the loop counters take two slots where the original shares one; SHOOT_TARGET tail merged into UNIT_ATTACK_UNIT, register allocation

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
