# RenderStatusMenu_Army (0x00447FA0)

- Score: **77.4%**
- Source: `src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp`
- Best raw score kept in `status/best-raw/0x00447FA0_RenderStatusMenu_Army.cpp` (see its header and README.md there)

## Status line

(counted: 75.5 since the fear factor is tested as > 0, the original's compare against its zero register, structurally closer: kind 0.9554 -> 0.9590, delta 6 -> 6; the 77.4% source is kept in status/best-raw) arms rebuilt in the original's layout (troops arm last, the % call in each bonus arm); left: which constant gets the callee-saved registers - the original keeps 0 in ebx throughout (firstGroupIcon spilled) and 1 in edi in the bonus arms, ours keeps 1 and firstGroupIcon in ebx

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/StatusMenus/RenderStatusMenu_Army.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
