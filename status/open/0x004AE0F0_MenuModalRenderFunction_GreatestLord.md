# MenuModalRenderFunction_GreatestLord (0x004AE0F0)

- Score: **98.7%**
- Source: `src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp`

## Status line

code exact in the unit compile; left: the display rank and the uninitialised count share the slot of the sort rank (esp+0x14) where the original puts them with bestTieBreaker (esp+0x10)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuModals/GreatestLord/MenuModalRenderFunction_GreatestLord.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-24)

89.4 -> 98.7, unit compile exact apart from stack slots (`--sbs -s`):

- Name call: the original builds `rowY + nameOffsetY` with `lea edx, [edi + ebx]`; ours added in place into ebx
  (RegAssign preference: the add's first operand, nameOffsetY, was dead). Writing the operands the other way
  round is canonicalised. Fix: three identical arms on `nameOffsetY == K` around the gold load behind the call
  keep nameOffsetY alive (placeOilsmelter lever); the temporary then rotates to edx and every register behind it
  lines up.
- Selection loop: `best = i;` first, then the tie breaker and the value: the tie-breaker load goes to esi and the
  store comes behind `mov edx, ecx` as in the original.

Left: the display rank (wt 4) and count's memory home (the uninitialised read when no table branch runs) are in
the colour of the sort rank and frameWidth (esp+0x14) in ours, in the colour of bestTieBreaker and the entry
pointers (esp+0x10) in the original. Tried without effect (still 5 slot rows): declaration order of bestValue /
bestTieBreaker / count / frameWidth / frameHeight, the display counter or the sort counter declared outside the
loop or renamed, rowY moved. Three arms on `ranking[rank + 1] = ...` (sort rank +2) break the code (delta 1).
`slot_probe.py` lists the elements; the colour each joins is not printed yet (colorElemental 0x10beb760).


## Findings

(none written yet)
