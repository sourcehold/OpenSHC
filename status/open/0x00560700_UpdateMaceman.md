# UpdateMaceman (0x00560700)

- Score: **99.9%**
- Source: `src/OpenSHC/Map/Units/UpdateMaceman.cpp`

## Status line

99.9 with OPENSHC_FUNCTION_VISIBILITY_UNITS on; unit compile exact; the constants 1 and 0 of the walking state are in the original's registers through three identical arms around the first speed store

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateMaceman.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateMaceman.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UpdateMaceman.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21)

The epilogue order of the moat-dig block is fixed (commit 2097594add): `break` instead of `return` at the end of
the `advanceMoatDigProgress` block makes the `building <= 0` exit of the wall-attack state merge into this tail
and not into the identical tail of the remove-moat state. Do not turn it back into `return`. Mechanism in
msvc-backend.md, "Where a callee-saved `pop` lands".

Left are register choices only (see the status line): the constants 1 and 0 of the walking state swap eax and ecx,
and one dead `lea` targets eax instead of esi. If `quick_diff.py --targets` still lists branches for this
function, check them before anything else.
