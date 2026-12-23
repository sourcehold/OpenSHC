# applyAIV (0x004EF0D0)

- Score: **95.3%**
- Source: `src/OpenSHC/AI/AIVState/applyAIV.cpp`

## Status line

orig spills y in loop 1; in-unit 0.9965 (567/569): besides the slots, the original enters the wall loop with y = 0 in ebx stored to startY and jumps over the back edge's startY reload; for (y = startY;; y = startY) with a break, while (true) with the reload after the break, a goto into the loop and y = startY at the loop end all measure 0.80

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AIVState/applyAIV.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AIVState/applyAIV.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AIVState/applyAIV.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings



## Sweep (2026-12-23, source unchanged)

`armsweep.sh` on the first loop: two vanishing tests on x, index, aivID or `(int)this` around the
`isHandled[index] = 1` stores, `keepDefined = TRUE` and the quantity store: equal to the current 28 rows or
worse; y is not spilled in any of them.
