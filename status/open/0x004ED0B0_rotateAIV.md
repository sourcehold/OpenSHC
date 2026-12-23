# rotateAIV (0x004ED0B0)

- Score: **97.2%**
- Source: `src/OpenSHC/AI/AIVState/rotateAIV.cpp`

## Status line

lea order of the loop base pointers

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AIVState/rotateAIV.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AIVState/rotateAIV.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AIVState/rotateAIV.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_rot`)

Only the order of the four loop pointer `lea`s differs, in two of the three loops. Original, first loop:
destination constructions, destination steps, source constructions, source steps; ours has the destination
steps last. Second loop, original: source and destination of the constructions, then of the steps; ours both
sources first. Writing the steps statement in front of the constructions statement in either loop makes it
worse (20 and 24 rows against 6).
