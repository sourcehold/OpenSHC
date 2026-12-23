# sellExcessGoods (0x004D1D60)

- Score: **81.2%**
- Source: `src/OpenSHC/AI/AICState/sellExcessGoods.cpp`

## Status line

two vanishing tests on the variance around the first amount read give every register but two: the player offset and the variance swap esi and edi; instructions equal (132)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AICState/sellExcessGoods.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AICState/sellExcessGoods.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AICState/sellExcessGoods.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_sell`)

Registers only: ebx / ebp and esi / edi are swapped, everything else is equal including slots. Round one in ours
serves the sell-list pointer of the inner loop (key 72) first (esi), then the variance (-4, edi), the resource
offset (-26, ebx) and the AIC row (-28, ebp). The original's registers are that list with the variance in
front of the pointer and the AIC row in front of the offset (two points apart).

Added 2026-12-23: the three-arm lever around `amount += variance` lowers the variance (-4 to -8) and every
other long-lived value with it; the inner loop's pointer (72) stays first.
