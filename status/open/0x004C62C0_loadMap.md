# loadMap (0x004C62C0)

- Score: **98.5%**
- Source: `src/OpenSHC/Map/MapPropertiesState/loadMap.cpp`

## Status line

Asm differs: the playerSlotID restore takes eax and is scheduled ahead of the hintRevealed[4..7] store, the original loads hintRevealed[4..7] into eax first and the slot ID into ecx; restore statement orders measured, none moves it

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/loadMap.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/loadMap.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/loadMap.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_load`)

One block differs (lines 100 to 104). The original loads the upper half of the saved hint bytes into eax first,
then the slot ID into ecx, stores the slot ID, the upper half, `fullID[slot] = 1`, then the lower half through
ecx; lady is stored between the two loads. Ours loads the slot ID into eax and stores it and the array element
before touching the saved bytes. Read as a rotation the original has the upper half taken before the slot ID
while edx (the 1) is busy. The upper half as a named local read in front of the slot write, and the two
`memcpy` in the other order, are folded back to the same code. The cookie row in the unit diff (`esp + 0x34`)
is the listing's `__$ArrayPad$` symbol, not a slot difference.
