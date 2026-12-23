# renderOrMeasureMultilineText (0x00472EF0)

- Score: **97.4%**
- Source: `src/OpenSHC/Text/FontSizeClass/renderOrMeasureMultilineText.cpp`

## Status line

compiled with the FontSizeClass functions it calls in its translation unit, as in the original (0x00467810-0x00479540 is one unit); all instructions and registers match; two stack slots are swapped: the original keeps this at esp+30 and the count of rendered characters at esp+40, ours the other way round

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Text/FontSizeClass/renderOrMeasureMultilineText.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Text/FontSizeClass/renderOrMeasureMultilineText.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Text/FontSizeClass/renderOrMeasureMultilineText.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Slots of `this` and renderedChars (2026-12-23, source unchanged; scratch folder `rmt`)

The original has the `this` spill at esp+0x30 and renderedChars at esp+0x40, ours the other way round;
everything else matches. Three vanishing arms on `(int)this` around 14 statements of the function: around
a `break` nothing changes (the arms are folded), around the width, stop flag or word count statements the
registers of the loop move (28 to 68 differing rows against 15).

Not tried yet: lowering the weight of renderedChars (its initialisation or the `+= length` written
through another variable).
