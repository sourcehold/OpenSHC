# processDamageToBuilding (0x00516B80)

- Score: **99.1%**
- Source: `src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp`

## Status line

Counts and kinds equal (707 instructions), the original's registers. The owner is read again into a second variable in each video arm (owner then never crosses a call and playerID gets ebx), destroyed has a memory home, the tower arms set only replaced and destroyed is set once behind a test of it, one owner variable for the video, tower and rubble arms. Left: replaced and destroyed sit in each other's stack slot

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/processDamageToBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   246 ja       ->   254 mov ebx, dword ptr [esp+N]         ours   246 ->   253 mov eax, dword ptr [esp+N]         src 150
target  orig   272 jne      ->   276 movsx eax, word ptr [esi + G]      ours   271 ->   275 cmp dword ptr [esp+N], 0x1         src 175
target  orig   290 jle      ->   293 add dword ptr [ebx*4 + G], edx     ours   288 ->   291 mov eax, dword ptr [esp+N]         src 189
target  orig   306 ja       ->   315 push ebx                           ours   304 ->   313 mov edx, dword ptr [esp+N]         src 196
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 90.6 -> 99.1; delta 3 -> 0, kind 1.0, 707 instructions, the original's registers)

1. `owner` read in front of the rebuild-delay test (the constant 1 in edx).
2. **The owner is read again into a second variable in each video arm**
   (`buildingOwner = buildings[buildingID].owner; playAnger2Bik...(buildingOwner, playerID)`), and the team test
   after the switch uses that variable. The original's `mov [esp+0x34], eax` just in front of each of the two
   calls is the store of a spilled variable defined in that arm. The re-read folds into the `owner` value still
   in eax, so `owner` no longer crosses a call and takes eax; playerID's piece gets ebx unopposed. A plain copy
   (`buildingOwner = owner`) is merged back and changes nothing.
3. `destroyed` has a dead address-taking (was volatile) and the function ends
   `return replaced ? FALSE : destroyed;`: `neg / sbb / not / and eax, [destroyed]`.
4. The five tower arms only set `replaced = TRUE`; `destroyed = TRUE` is written once after the switch as
   `if (replaced != FALSE) { destroyed = TRUE; }`. With both stores in each arm the constant 1 has two stores in
   a block (benefit 1) and keeps eax; with one per block both are immediates, jump threading removes the test,
   and the arms tail-merge with arm 1 surviving, as in the original.
5. One `buildingOwner` variable for the video arms, the five tower arms and the rubble block: the original keeps
   all of them in damageUnk's parameter slot; separate locals each took playerID's slot.

## Still open (after this pass)

`replaced` and `destroyed` sit in each other's slot (original: replaced [esp+0x10], destroyed [esp+0x14]).
`slot_probe.py` gives weights destroyed 9, replaced 7; the heavier gets the lower address. Doubling the
`replaced` stores in two tower arms (identical arms around the sound call) does swap the slots, but the tests
stay in the code (711 instructions). So the original's `replaced` had at least as many references as
`destroyed` before the late merges.

Tried: tower arms ending in `goto` to a labelled `destroyed = TRUE` (the survivor becomes arm 5); the
`damageUnk` parameter reused as the tower owner (moves the smelter and gatehouse slots); `replaced` volatile or
with a memory home.
