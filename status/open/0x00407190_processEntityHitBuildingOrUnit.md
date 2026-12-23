# processEntityHitBuildingOrUnit (0x00407190)

- Score: **92.6%**
- Source: `src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp`

## Status line

brazier building load: the original keeps building short (movzx ecx; test cx, cx; movsx ecx, cx), ours as int loads with movsx and swaps tile/building registers, but the short form costs the round-robin pick that keeps the brazier height arms apart; mov eax, edi / mov edi, ebx shuffle in the two debris loops; register rotation in the gate-house loop

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/processEntityHitBuildingOrUnit.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23; scratch folder `me_hit`)

Done, 90.9 -> 92.6: every stack slot is now the original's (`slot_probe.py`, side by side with `-s`).

- `this` and `result` were swapped: result had weight 10 against 9. One `return result` behind an if / else in
  the shared tail in place of an early `return result` inside the `if` takes one reference off; at equal weight
  `this` comes first.
- The counters of the two debris loops sat two slots too high. In the original they share the slot of `result`
  (dead there). An element takes an existing colour from the newest backwards, so the counter has to be listed
  right behind `result`: as one variable for both loops (`debrisIndex`, weight 6) it is, as two block-scoped
  `i` of weight 3 each it comes behind `cloudHeight` and joins that colour.

Open, all three measured:

1. **Brazier building** (line 105): the original loads it zero-extended, tests 16 bits and sign-extends in place
   (`movzx ecx; test cx, cx; movsx ecx, cx`). `ushort` / `short` for the local gives exactly that, but the
   sign extension is then a temporary that takes one rotation step (`regassign_probe.py`: op c5, no preferred
   register), the two brazier height arms get eax / ecx in place of ecx / edx, and the second one becomes
   identical to the third flag arm and is merged away (three instructions lost). In the original the height
   load of the `+ 15` arm refuses eax although the tile dies there. Tried without effect: the extension written
   back into the variable, a named index, the tile field read directly, casts and named locals on the call
   result. A `(byte)` cast on the call result takes the missing step (arms right) but costs a `movzx`.
   Needed: one rotation step between the switch and the `+ 15` arm that leaves no instruction, or the tile
   live behind that load.
2. **Debris loops** (lines 418 to 447): the original copies the divisor 80 (`mov edi, ebx`) for the second
   division and keeps microX in ebp; ours keeps 80 in ebx for both and microX in edi. That is the constant 80
   in two pieces in the original against one in ours; the flags in front of the loop are in ebx in the original
   and edi in ours.
3. The store of `tile` to its home is issued one instruction earlier in ours (line 59).

Added 2026-12-23: the liveness lever of placeOilsmelter (two tests on the brazier tile behind the `+ 15` store)
would give the missing refusal of eax, but the only statement behind that store is `goto linkEntity`, and arms
that hold nothing but a goto are folded before allocation (no change); arms that set `result` cost code.

Added 2026-12-23, debris loops: `mov edi, ebx` in front of the second division is a transfer between two pieces
of the constant 80 (ebx for the first division, edi for the second), not a second constant: giving one of the
two 80s another type (`80L`, `(short)80`) changes nothing. For the second piece to leave ebx something has to
hold ebx there that leaves no instruction; the two `push 0` of the call are the candidates (a zero piece that
is coloured and then written as immediates), the same kind of invisible holder as in shootProjectile.
