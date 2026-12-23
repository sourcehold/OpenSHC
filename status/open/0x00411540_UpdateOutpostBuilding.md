# UpdateOutpostBuilding (0x00411540)

- Score: **99.9%**
- Source: `src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp`

## Status line

two vanishing tests on the tribe ID around the first batch timer store and the army sum as armySize + pendingRecruitCount: every instruction is the original's; left: one jge lands on another copy of the same block. cmake/unit-padding.txt gives the next unit member (UpdateStockpile.cpp) 16 symbols, which keeps the symbol count where UpdateCatapultBuilding and UpdateFireBallistaBuilding (later in the unit) stay at 100

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateOutpostBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   390 jge      ->   427 cmp ecx, 0x64                      ours   390 ->   430 add word ptr [eax + G], 0x1        src 234
target  orig   698 jle      ->   725 mov ecx, dword ptr [esp+N]         ours   699 ->   726 mov ecx, dword ptr [esp+N]         src 388
target  orig   701 jne      ->   725 mov ecx, dword ptr [esp+N]         ours   702 ->   726 mov ecx, dword ptr [esp+N]         src 388
target  orig   704 je       ->   726 mov edx, dword ptr [esp+N]         ours   705 ->   727 mov eax, dword ptr [G]             src 388
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23; scratch folder `me_outpost`)

96.8 -> 98.4 with two changes found through `regassign_probe.py`:

- The centre of the garrison scan was held in two named locals (`centerX`, `centerY`). Named values are colouring
  candidates; in the original `x + half` and `half + y` are block-local values (each expression written out where
  it is used, the compiler shares them). That makes the x load a temporary which takes one rotation step, builds
  the centre row in the register of the half width, and puts every later scratch register of the block and of
  the tribe test behind it one step on, as in the original.
- `index` declared in front of `tribeID`: the two home stores are issued in the original's order.

Left: the batch size (lines 386 to 392 and the loop test). The original writes `mov [slot], 1`, has the value in
edx only from the division on, and reloads it (`mov edx, [slot]`) on the path that skips the if; its slot is 0x14.
Ours writes `mov edx, 1; mov [slot], edx`, needs no reload, slot 0x18. In ours the web fails round one (key -55)
and round three serves one piece with all seven references, the initialisation included. Tried without effect:
`uint`, `++batchSize` for the reset, the counter declared outside the `for`. Worse: a memory home through dead
address-taking (own slot, frame 0x20), the initialisation in front of the random call (esi) or in front of the
unit type read (the whole function shifts).

Added 2026-12-23, batch size: the initialisation written in three identical arms (plain if / else-if, nested,
or a switch; tests on globals or on the unit type) puts the variable into the original's slot and gives the
immediate store with a reload in two of the arms, but one arm always keeps `mov edx, 1; mov [slot], edx` and
its test stays (862 instructions). Two arms: no change. Four or five arms, or three copies of the `if` that
follows: other slots and registers move. Not taken.

Added 2026-12-23 (later): the original's shape is the one of TriggerPlaceBuildingCommand before its fix: the
reload `mov edx, [slot]` (with `mov ecx, [esp + 0x28]`) sits in one block that the three false edges of the
`delay > 0 && size == 0 && aiType != 0` chain jump to, i.e. the allocator's enter-loads on those edges, merged
late; the initial store is an immediate because it lies outside the register piece. There the fix was one arm
per failed test holding the read of a global; here the value on the false edges is the variable's own home
slot, and no source statement produces a bare reload. Three vanishing arms holding `batchSize = 1;` followed
by a plain `batchSize = 1;` compile exactly like the current source (the arms' stores are the same constant
and are removed early).
