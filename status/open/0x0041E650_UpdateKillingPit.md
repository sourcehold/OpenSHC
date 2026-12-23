# UpdateKillingPit (0x0041E650)

- Score: **52.9%**
- Source: `src/OpenSHC/Map/Buildings/UpdateKillingPit.cpp`

## Status line

Register allocation differs; the same at all 64 TU symbol counts (real_shift_sweep), so not the binning

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateKillingPit.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateKillingPit.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateKillingPit.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged)

Registers only (121 of 121 instructions, kinds and slots equal): the original holds DAT_CurrentBuildingID in
edx and every temporary in ecx, ours the reverse. In ours the ID is served third in round one with ecx and edx
both legal and takes ecx, the lower one (`color_probe.py`). For the original's choice ecx has to be refused to
it, which nothing in the instruction stream shows. Forms of the tile building test (operand order, no local,
`ushort`, a named copy of the ID) change nothing.
