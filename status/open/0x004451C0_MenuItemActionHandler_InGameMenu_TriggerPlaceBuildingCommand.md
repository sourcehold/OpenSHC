# MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand (0x004451C0)

- Score: **97.8%**
- Source: `src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp`

## Status line

Rebuilt block by block from the listing; size-exact. Match-driven forms: the click coordinates read in both arms of the scrolling test (the original's early save of ebp and edi), locals for the placement tile used by the first check only, the clicked Y in a local read before the pitch ditch test and again at the tile, a volatile store of the last drag tile, the scribe arms of the final switch as separate case groups (tools/compiler-internals/switch_split.py), the flag arm entered by goto inside the scope of the brazier's cost pair so that the heads arm stays outside it (shared stack slots and the tail call), the moat command as an else-if chain with one call. Left: the two slots of the cost pair swapped ([esp+0x10]/[esp+0x14]), ecx/edx swapped between x and offsetX in the tent preview, the clicked Y loaded before the pitch ditch test (original: on the edge that skips the tile), mov esi, 0xb one instruction early in the large flag arm

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22: 77.9 -> 91.2; kind 0.9550 -> 0.9927, delta 37 -> 6; 1506 instructions against 1504)

Five differences found and fixed; each is described in `tools/compiler-internals/msvc-backend.md`.

1. **Prologue.** The original pushes ebp and edi before the `leftClickStart` test and esi after it. The click
   coordinates are read in both arms of the test ("Where the saves go"). This also gave the push order and all
   epilogues.
2. **The clicked tile after the placement offset.** Ours kept `DAT_ClickedTileX/Y` in ecx and edx across every
   call from the offset computation to the tent preview. Locals `placeX`/`placeY` for the stored values, used by
   the first `checkBuildingCanBePlacedHere` (KEEP3, default and the non-editor call), make the globals lose the
   first colouring round ("A global assigned from a named local"). `color_probe.py WRAPPER --name ... --uses`:
   before, candidates 39e/39d with keys 134/126 in ecx/edx; after, `placeX`/`placeY` 132 and the globals 58/50
   uncoloured.
3. **Heads on spikes block.** `x` before `y`, and the entity type stored after the height.
4. **Final switch.** The scribe arms as separate case groups (gardens 1-6 | 7-12, statues | shrines, bear).
   `python tools/compiler-internals/switch_split.py 66 160-165 166-171 175 176-177 190-194 301-308 310-311
   313-317 318-322 324 325-328 330 358` prints the original's tree.
5. **Pitch ditch block.** `y` assigned on both paths and a volatile store of `DAT_00b96110 = 0` (both are
   match-driven; see the comments in the source).

Scratch commands used: the function compiled in its unit with
`reccmp/exe/.venv/Scripts/python <unitqd.py> SRC [VARIANT] [--structural] [-q]`; the wrapper it leaves in
`build-RelWithDebInfo/batch/unitqd/` is what `color_probe.py` takes.

## Second pass with c2 under cdb (2026-12-22: 91.2 -> 97.8, size-exact, 1504 instructions)

See `tools/compiler-internals/msvc-backend.md`, "A tail call inside the scope of an address-taken local".

- Flag arm: one cost pair for brazier and flag, flag arm entered by `goto` inside that scope, heads arm outside
  it. Found by tracing `PpCallRetToJmp`: the refusal comes from `PpCallTupleReferencesStack`.
- Flag arm: image offsets reused as the entity position; statement orders (offsetX, offsetY, first; parameter
  stores 0, 3, 4, 5, 1, 2; entity type before the sound call in the TYPE1 arm).
- Moat command: else-if chain and one call (no hoisted `push 0x15`).
- Clicked Y: read before the pitch ditch test and again at the tile; no `else` block.
- Heads arm: parameter 0 stored before parameter 5.

Scratch probes used (not in the repository, each about 20 lines on `slot_probe.run`): breakpoints on
0x10c5cef0 / 0x10b2d31c / 0x10c5d7f0 for the tail call, `tuple_dump.py --at final,preencode --lines` for the
head merge, `color_probe.py` (full trace) for the two extra register pieces.

## Still open

1. **Slots of the cost pair.** Original: first at [esp+0x10], second at [esp+0x14], and the uninitialised
   reads (offsets, entity type) come from second's slot. Ours: the other way round. `slot_probe.py` shows second
   with weight 8 and first with 7, and first sharing a colour with the three never-stored locals (colour weight
   10 against 8). Declaration order changes nothing. A separate `height` local in the flag arm makes the frame
   12. Next: find which of the two the original references once more (a store merged away later counts).
2. **Tent preview:** x in edx and offsetX in ecx, the original has them the other way round. Keys are tied at 67
   (`color_probe.py`: offsetX id 3d8, x id 3d7, offsetY id 3d5); declaration order does not change the ids.
3. **Clicked Y** is loaded before `cmp [leftClickState]` in ours; the original loads it on the edge that skips
   the tile (0x445e6a). Same instruction count.
4. `mov esi, 0xb` in the TYPE1 arm of the flag's second switch sits after `lea edi` in the original (scheduler).
