# rotateAIV (0x004ED0B0)

- Score: **99.1%**
- Source: `src/OpenSHC/AI/AIVState/rotateAIV.cpp`

## Status line

first loop exact (destination columns as explicit pointers); left: in the 180 degree loop the source steps pointer is set up in front of the destination constructions pointer (the original has it behind)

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

## 97.2 -> 99.1 (2026-12-23)

First loop: the destination columns as pointers of their own (`columnConstructions`, `columnSteps`, declared
in that order in front of the loop, indexed `[x * 100]`, decremented steps first at the end of the y loop).
Explicit pointers are initialised where they are declared, the strength-reduced source pointers behind them:
the original's order. The spelling of the two statements (pointer locals, value locals) does not matter; the
decrement order decides which pointer is the spilled one.

Second loop (180 degrees), still open: the original has source constructions, destination constructions,
source steps, destination steps; ours has both sources first. Explicit destination row pointers, explicit
source pointers, and each of the four alone: 7 to 17 rows against 2.
