# updateTribeCombatStanceBehavior (0x0052A7D0)

- Score: **83.7%**
- Source: `src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp`
- Best raw score kept in `status/best-raw/0x0052A7D0_updateTribeCombatStanceBehavior.cpp` (see its header and README.md there)

## Status line

Asm differs (counted: 72.9 since the x distance first and the `<= 0` size test, structurally closer: kind 0.9772 -> 0.9805, delta 6 -> 4; the 83.7% source is kept in status/best-raw); left: in the aggressive-stance scan the slot address and the tribe offset are hoisted differently; seeing getUnitIDForIndexInTribe in the same unit makes it worse (0.72)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   113 jl       ->    56 mov ecx, dword ptr [esp+N]         ours   113 ->    56 movsx eax, word ptr [esi + 0x2b8]  src 71
target  orig   173 je       ->   303 pop edi                            ours   171 ->   295 cmp word ptr [esi + 0x2a2], 0x0    src 167
target  orig   244 jl       ->   303 pop edi                            ours   242 ->   295 cmp word ptr [esi + 0x2a2], 0x0    src 210
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21)

Two jumps (`je` at source line 167, `jl` at 210) land on `pop edi` in the original and on a compare in ours. They
follow from the known difference in the aggressive-stance scan (slot address and tribe offset hoisted
differently), not from a tail-merge partner. Nothing new tried this pass.
