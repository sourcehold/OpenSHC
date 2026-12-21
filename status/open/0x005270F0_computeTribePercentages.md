# computeTribePercentages (0x005270F0)

- Score: **98.3%**
- Source: `src/OpenSHC/Map/Units/TribesState/computeTribePercentages.cpp`

## Status line

Asm differs: this lives in a stack slot and is reloaded for both calls as in the original, and the tribe ID argument is read volatile so the loop head loads this before it as the original does; left is the loop-head padding (the original jumps over it, ours runs a nop)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/computeTribePercentages.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/computeTribePercentages.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/computeTribePercentages.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
