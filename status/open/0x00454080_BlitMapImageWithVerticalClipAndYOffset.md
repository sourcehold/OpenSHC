# BlitMapImageWithVerticalClipAndYOffset (0x00454080)

- Score: **93.0%**
- Source: `src/OpenSHC/Rendering/BlitMapImageWithVerticalClipAndYOffset.cpp`

## Status line

C++ head before the handwritten asm: the top clip takes the row count into a local (stored back to the global once) and a separate clippedRows value assigned to skip last, which gives the original's esi/ecx/edx for skip/nextSkip/rows; remaining: the bottom clip, where the original loads the surface end into edi before the compare and reloads drawY from its stack home (379 instructions against 380); an end local, a volatile drawY read and both together measure lower; the asm block matches

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/BlitMapImageWithVerticalClipAndYOffset.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/BlitMapImageWithVerticalClipAndYOffset.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/BlitMapImageWithVerticalClipAndYOffset.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
