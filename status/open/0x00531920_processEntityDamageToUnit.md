# processEntityDamageToUnit (0x00531920)

- Score: **96.3%**
- Source: `src/OpenSHC/Map/Units/UnitsState/processEntityDamageToUnit.cpp`

## Status line

Style pass, asm differs: four register / load-order choices left; the reading is one side of a tie that moves with the declaration count (this build: 95.3 -> 95.6 with the entity height read before the unit altitude, which gives the original's zero register after the instant-kill test; left: the entity row offset is reloaded per path where the original keeps it in ebp); the unit altitude built in two steps (building height, then += terrain height): counts equal now (676 instructions, delta 3 -> 0)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/processEntityDamageToUnit.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/processEntityDamageToUnit.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/processEntityDamageToUnit.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    61 je       ->   131 pop edi                            ours    61 ->    52 pop edi                            src 110
target  orig   232 je       ->   239 cmp dword ptr [G], 0x0             ours   232 ->   241 mov ebp, dword ptr [esp+N]         src 223
target  orig   235 je       ->   239 cmp dword ptr [G], 0x0             ours   235 ->   241 mov ebp, dword ptr [esp+N]         src 223
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21)

`quick_diff.py --targets`: the `return FALSE` at source line 110 lands on a later copy of the epilogue in the
original and on an earlier one in ours. This is not the cheap `return`/`break` case of UpdateMaceman: all exits
here are `return FALSE`, and the diff has deeper differences (the entity row offset that the original keeps in
ebp is reloaded per path in ours, see the status line). Solve the ebp difference first; the jump target will
probably follow.

## Recovered from a cut-off agent (2026-12-22: 96.3, delta 3 -> 0, 676 instructions as the original)

The agent ran out of usage before reporting; its 24 variants were scored afterwards. `v9b.cpp` is applied (v9c,
v9d, v9e score the same): the unit altitude built in two steps,
`int _unitAltitude = units[unitID].buildingHeight; int const _terrainHeight = units[unitID].terrainOrClimbHeight;
_unitAltitude += _terrainHeight;`. The base had two `mov` and one `jmp` too many. Four hunks of two
instructions are left in the unit diff (registers / load order). Its probe outputs (`v10.r2` .. `v10.r10`,
`*.uses`, `v8a.sched`) are still in its scratch folder.
