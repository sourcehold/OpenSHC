# UpdateBatteringRamBuilding (0x00420120)

- Score: **77.0%**
- Source: `src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp`
- Best raw score kept in `status/best-raw/0x00420120_UpdateBatteringRamBuilding.cpp` (see its header and README.md there)

## Status line

Register allocation differs (counted: 73.8 since the result-tile local, structurally closer: kind 0.944 -> 0.955, delta 7 -> 5; the 77.0 source is kept in status/best-raw): the tile local gives the original's 16-bit height temp and the zero rematerialised after it, but i still takes ebx where the original keeps the zero there across the worker loop and spills i; the same at all 64 TU symbol counts (real_shift_sweep), so not the binning

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21)

Same function body as the other two siege workshops (UpdateSiegeTowerBuilding 0x0041FC90,
UpdateBatteringRamBuilding 0x00420120, UpdateShieldBuilding 0x004205B0); what works for one works for all three.
Measured on UpdateShieldBuilding.

The difference (see also msvc-backend.md, "What moves the zero's key: measured"): the original keeps the constant
0 in ebx across the worker loop and has `i` on the stack (`add esp, 0xc`); ours gives ebx to `i` (key 258) and
the zero (key 94) gets pieces only.

The lever that solved UpdateGranary (identical arms merged after allocation, which doubles a constant's uses)
does **not** work inside this loop. `color_probe.py unit_001.cpp --name UpdateShieldBuilding --uses --postspill`:

| variant | key of `i` | key of the zero |
|---|---|---|
| committed | 258 | 94 |
| `totalSizeOfPathPlan = 0; movementCooldown = 0;` in two arms (`workerID > 4`) | 142 | 1 |
| the same in three arms | 134 | 5 |
| `cachedState.generic = 0` in three arms | 190 | 23 |
| both of the above | 80 | -69 |

Branches inside the loop lower both keys (a key falls with every block the range crosses without a use), and the
zero falls faster than `i`. Three arms bring delta from 5 to 3 but the registers get worse (ratio 0.82 -> 0.65).

The whole loop in two or three identical arms (`unitID > 4`, `position > 4`): the loops are not merged back
(322 / 389 instructions against 259).

## Idea not tried

The zero needs about four more uses in the straight-line loop body, or `i` fewer. Uses that are duplicated
without a branch are needed: for example the same zero store written twice in a row to the same field (the
second is removed as dead only if that happens after allocation), or a store through an alias the compiler
merges late. Also not tried: duplicated arms outside the loop for the zero stores before and after it.

## Tried 2026-12-21 (after UpdateGranary reached 100%)

- The idea above, arms outside the loop: `currentEmployeeCount = 0` after the worker loop and
  `facingDirection = 0` each in two or three identical arms on `currentPlayerSlotID > 4` (alone and together).
  The code is byte for byte the committed one (ratio 0.8155, 256 instructions): no effect on the zero's key.
- Not tried yet, from UpdateGranary (msvc-backend.md, "Jump threading"): the AI test near the end
  (`currentPlayerFullIDArray[owner field] == -1 && currentAIArray[owner field] == 0`) as an inlined helper with an
  int parameter, and a second variable where the original re-tests a value. Check the original's listing for a
  scaled index there first.
