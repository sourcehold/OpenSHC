# drawFlagsAndUnitDestinations (0x00523A30)

- Score: **94.7%**
- Source: `src/OpenSHC/Map/Units/TribesState/drawFlagsAndUnitDestinations.cpp`

## Status line

Asm differs: this now lives in a stack slot (frame 8 as in the original) and the building and pitch IDs are widened before their tests; left: the slots of this and the unit index are swapped, the original also reloads this in the loop preheader (the allocator's own split of a spilled this, which a local cannot reproduce), the owner compare has its operands the other way round and the flag-frame sum adds the index before y (no order of the four terms changes it)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/drawFlagsAndUnitDestinations.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/drawFlagsAndUnitDestinations.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/drawFlagsAndUnitDestinations.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    58 jmp      ->    61 mov eax, dword ptr [esp+N]         ours    57 ->    59 mov eax, dword ptr [esp+N]         src 68
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
