# budgetFloodFillOnCertainPathLayer (0x0049DDC0)

- Score: **94.5%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp`

## Status line

Two stack slots exchanged: the original has the current tile at esp+0x14 and the this spill at esp+0x18, ours the reverse; both elements have weight 5 (slot_probe.py), so the order is the QSortColors tie between them; declaration order, queue position, tile scope and the exit-check forms measured without moving it. Everything else is identical

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/budgetFloodFillOnCertainPathLayer.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_flood`)

Slots only: the current tile and the `this` spill sit in each other's slot, both with weight 5, and the frame is
sorted (`QSortColors` runs: it holds the queue array). The three-identical-arms lever of processDamageToBuilding
does not apply: the tile is a spilled register value, not a variable with plain stores. Around its definition,
around the layer store or around the x / y reads the arms change the registers of the whole loop (40 to 49
rows); around the candidate sum the function falls apart. Operand order of the generation compare and of the
candidate sum, and a named generation, move code and not the slots.

## Sweep (2026-12-23, source unchanged)

`armsweep.sh`: two vanishing tests on readIndex, writeIndex, budget, marker or `(int)this` around the tile read,
the x / y reads, the first layer store and `readIndex++`: every variant is worse than the current ten rows
(15 to 51). The two slots (tile, `this` spill) stay tied.

## Tie of the two slots (2026-12-23, source unchanged; scratch folder `bff`)

- The tile declared at the top of the function, behind `writeIndex`, in front of the queue, as a non-const
  `uint` or as an `int`: the same ten rows (the `int` costs one more).
- `real_shift_sweep.py --unit` over 64 symbol counts: one code for all shifts, so the tie is not decided by
  the symbol count.
