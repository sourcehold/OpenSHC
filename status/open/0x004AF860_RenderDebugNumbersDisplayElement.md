# RenderDebugNumbersDisplayElement (0x004AF860)

- Score: **98.1%**
- Source: `src/OpenSHC/UI/DisplayElements/RenderDebugNumbersDisplayElement.cpp`

## Status line

Same instructions as the original; two operands read as a neighbouring global (the tick rate buffer - 4, the duration buffer + 404), because Globals.cpp lays INT_GameLoopTimeDataIndex in front of the two buffers and the original behind them

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/DisplayElements/RenderDebugNumbersDisplayElement.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/DisplayElements/RenderDebugNumbersDisplayElement.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/DisplayElements/RenderDebugNumbersDisplayElement.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings



## 80.6 -> 83.8 (2026-12-23, automatic sweep)

Three identical arms behind two tests on `averageDuration` around `maxDuration = entry[1];`: kinds and delta
unchanged (0.9712, 5), shape 0.8946 -> 0.9201, 34 -> 26 differing rows. The same arms with tests on
`tickRateSum` score the same.
