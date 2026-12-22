# MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand (0x004451C0)

- Score: **99.6%**
- Source: `src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp`

## Status line

Rebuilt block by block from the listing; size-exact. Match-driven forms: the click coordinates read in both arms of the scrolling test (the original's early save of ebp and edi), locals for the placement tile used by the first check only, the clicked Y in a local read before the pitch ditch test and again at the tile, a volatile store of the last drag tile, the scribe arms of the final switch as separate case groups (tools/compiler-internals/switch_split.py), the flag arm entered by goto inside the scope of the brazier's cost pair so that the heads arm stays outside it (shared stack slots and the tail call), the moat command as an else-if chain with one call., one reference more to the flag's frame local through identical arms (stack slot order), x before the image offset in the tent arms (register tie). Left: one instruction's position. The clicked Y is loaded before the pitch ditch test; the original loads it on the edge that skips the tile (0x445e6a), which is the allocator's own enter-load of the global there (see the note in status/open)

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

## Third pass (2026-12-22: 97.8 -> 99.6)

- **Slots of the cost pair.** `slot_probe.py`: second had weight 8, first 7; the heavier one is the list head and
  the never-stored locals join the *other* colour. One reference more to `first` gives the original's layout
  (first at [esp+0x10], offsets and entity type reading [esp+0x14]). Done with the two stores `offsetX = 15;
  first = 9;` in both arms of `if (DAT_GameSynchronyState.syncStatus > 4)`: merged again after the slots are laid
  out. The tested global must not be used nearby (`currentPlayerSlotID` is an argument two statements later and
  changed three loads). Arms with one store are merged before the count; `offsetY` in the arms changes the code.
- **Tent preview.** The three locals tie at key 67 and are served by descending candidate id; the ids follow the
  reverse of the order in which the arm's statements mention them. `++x` before `offsetX = ...` in every arm gives
  x ecx and offsetX edx. Names and declaration order do not matter.
- `entityType` after the first offset in the TYPE1 arm: `mov esi, 0xb` where the original has it.

## Still open

**The clicked Y on the edge that skips the tile (0x445e6a).** Ours loads Y before `cmp [leftClickState]`
(`int y = Y;` before the test, `y = Y;` again at the tile): same instruction count, one instruction elsewhere.

What the original is, from the traces (`color_probe.py`, with `OPENSHC_USES_NTH=3 ... --uses-full --uses-stage
8` for the third split round): no local at all. The reads of `DAT_ClickedTileY` at the tile, in the preview call
and in the tent are one register piece of the global's web, in eax, with the allocator's enter-loads at the tile
block and in the airlock blocks on the three false edges of the pitch ditch test (two airlocks with the same
content, merged late: the block at 0x445e6a).

Why ours does not build that piece (variant without the local, `status` text above calls it the plain form):

1. The web (key 58) loses round one, is split, and the piece with the three uses appears only in the third
   round (candidate b3: enter-loads at the two entries of the tile block and in the two airlocks, uses `lea`,
   `push`, copy to the tent's y). Its only legal register by then is eax.
2. In round two the last-drag-tile web was split too and its piece in the tile block (`cmp x, tile; cmp x, 0`)
   took eax, the cheapest. So b3 finds eax taken and is deferred (benefit 0). The original has that compare in
   ecx and the `lea` index in ecx: there the Y piece was coloured first.
3. So the order of the split rounds differs: in the original the Y piece exists one round earlier, or the
   drag-tile piece one round later.

Tried, all with the pieces of `buildingPlacementFail` (edx) and the drag tile (ecx) appearing as soon as an
`else` block or any explicit second read exists on those edges (their webs lose an enter-load, benefit 0 -> 2):
`else { y = Y; }`, the inverted `if`, a `goto` past the read at the top of the preview block, `place` as a goto,
volatile reads of the two globals (worse). Next idea: give the drag-tile compare a reason to avoid eax in round
two (something live in eax across the tile block), or find why the Y web's first split leaves the enter-load
after the bottom-left text call (line 885 of the round-two piece) inside the piece.
