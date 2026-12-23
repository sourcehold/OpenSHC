# findNearestEnemyAndHeadTowardsIt (0x0054A7B0)

- Score: **99.7%**
- Source: `src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp`

## Status line

Asm differs: the address of the unit's chasedEnemyUnitID in the last stance block is computed into eax, the original reuses esi (lea and store, two instructions)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/findNearestEnemyAndHeadTowardsIt.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## The chased-enemy address in esi (2026-12-23, 99.7, source unchanged; scratch folder `fne`)

Left: `lea esi, [edi + esi + 0x95a]` / `mov [esi], dx` in the original, eax in ours. On this path `this`
(esi) is dead behind the lea (the path leaves through the return), so esi is free for the address.

`color_probe.py --uses`: the address is candidate c204 (key 32, lines 337-338), coloured in a late round
with eax. It takes the first free register in the order eax, ecx, edx, then the callee-saved ones. Keeping
`_lookAhead` (eax) alive past it with vanishing arms around the `huntedBy` step gives ecx, not esi, so in
the original all three scratch registers conflict with the address: eax (`_lookAhead`), ecx (the chased ID
read for the compare) and edx (`_foundEnemyID`, loaded behind the branch).

- A pointer local for the field (declared at five places between `_lookAhead` and the test): base and
  index of every unit access in the function are exchanged (`[esi + edi + d]`, 61 rows).
- Arms on `(int)this`, `unitID`, `_foundEnemyID`, `_chosenRawDistance` around the three statements: no
  change or worse.

Next: make the chased ID read and `_foundEnemyID` candidates that overlap the address (named locals with a
second, vanishing use behind the store), together with the `_lookAhead` arms.
