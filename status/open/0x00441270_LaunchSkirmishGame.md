# LaunchSkirmishGame (0x00441270)

- Score: **63.0%**
- Source: `src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp`

## Status line

Frame equal (map file name buffer of 1008 bytes at the original's offset); the menu view switch as two calls (the original pushes the delay in each arm), the tech level test as <= 2, the AIV keep fallback after the AIV arm, the first loop's counter declared at the top and the saves in the original's order. Left: the original keeps the constant 1 in ebx until the AI keep loop and spills the trail type to a stack slot; ours gives ebx to the trail type at the first save (re-reading the global for either test pair or dropping the early counter does not move it), and the loop pointers and constants downstream follow

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
