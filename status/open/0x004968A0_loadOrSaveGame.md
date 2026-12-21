# loadOrSaveGame (0x004968A0)

- Score: **99.5%**
- Source: `src/OpenSHC/UI/MenuTextInputState/loadOrSaveGame.cpp`

## Status line

Reimplemented; the list state reset is written at the head of both action arms, so the constant 16 has the benefit to keep ebp (CmdPostspill); only the address of the unnamed exception handler differs

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuTextInputState/loadOrSaveGame.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuTextInputState/loadOrSaveGame.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuTextInputState/loadOrSaveGame.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
