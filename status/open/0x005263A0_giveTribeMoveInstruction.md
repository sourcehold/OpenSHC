# giveTribeMoveInstruction (0x005263A0)

- Score: **53.9%**
- Source: `src/OpenSHC/Map/Units/TribesState/giveTribeMoveInstruction.cpp`

## Status line

Asm differs: the original stores this to a stack slot at entry and reloads it, ours keeps it in edi, and the slots and registers of the locals follow from that; reading this back from a local through a volatile cast (the form that works in computeTribePercentages) does not change the picture here (quick_diff 0.50-0.55)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeMoveInstruction.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeMoveInstruction.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeMoveInstruction.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
