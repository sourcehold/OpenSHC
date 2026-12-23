# updateUnits (0x00579300)

- Score: **97.5%**
- Source: `src/OpenSHC/Map/Units/UnitsState/updateUnits.cpp`

## Status line

Style pass, asm differs: one block behind processUnitMove, the original reloads the slot after the fade store

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/updateUnits.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/updateUnits.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/updateUnits.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings



## Fade block behind processUnitMove (2026-12-23, source unchanged; scratch folder `me_upd`)

Original: slot ID in ecx, unit address in eax (`mov eax, ecx; imul; add eax, esi`), three tests through eax,
`mov byte [eax + 0x942], 0`, then the slot ID is loaded again into ecx inside the arm, and the join continues
with `imul ecx; add word [ecx + esi + 0x992], bx; lea eax, [ecx + esi]`. That is a slot local read again behind
the store: `int _slot = G; if (...) { units[_slot].fade = 0; _slot = G; } ++units[_slot].loopFrame16;`.

That form (and the plain form with the global everywhere) has the original's 1225 instructions and block
shape, but the slot takes eax and the address ecx, which shifts every scratch register of the following
blocks (48 rows against the current 5; register-insensitive 0.9820 against 0.9828). Not committed.

To get slot = ecx, address = eax: tests on `_moved` that fall away keep eax busy and give the slot ecx, but
the address then takes edx (10 rows). Tests reading a unit field through `_slot`, tests on `_slot`, an explicit
`Unit*` for the address with tests on the pointer: no change.
