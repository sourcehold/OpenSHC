# updateTribeCombatStanceBehavior (0x0052A7D0)

- Score: **92.4%**
- Source: `src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp`

## Status line

Counts and kinds equal (308 instructions). The slot is indexed in each expression, and the unit to attack is a second variable that keeps its copy through a volatile read (the original reloads the id and stores it again). Left: registers; the agent that found this form was cut off before reporting, its variants are scored in the open note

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

## Recovered from a cut-off agent (2026-12-22: 83.7 -> 92.4; delta 4 -> 0, kind 1.0, 308 instructions)

The agent ran out of usage before reporting. Its 28 variants were scored afterwards (one structural line each);
`n10.cpp` is applied: the attacker slot indexed in each expression (no slot local), and
`attackUnitID = *(int volatile*)&enemyUnitID;` as a second variable for the unit to attack. No analysis came
with it; the comment in the source is the agent's. Ranking of the best (unit compile; base: ratio 0.7362, kind
0.9805, delta 4):

| variant | ratio | kind | delta |
| --- | --- | --- | --- |
| n10, n11 | 0.9091 | 1.0000 | 0 |
| p5 | 0.7825 | 0.9968 | 0 |
| n4, n5 | 0.8590 | 0.9854 | 3 |

Left: registers only (ratio 0.91). The old best-raw copy is removed (this form scores above it).
