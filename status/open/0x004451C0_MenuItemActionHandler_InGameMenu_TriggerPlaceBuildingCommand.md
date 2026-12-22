# MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand (0x004451C0)

- Score: **91.2%**
- Source: `src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand.cpp`

## Status line

Rebuilt block by block from the listing. Match-driven forms: the click coordinates read in both arms of the scrolling test (the original's early save of ebp and edi), locals for the placement tile used by the first check only (the clicked tile is read from memory after it), the clicked Y in one local from the pitch ditch tile on, a volatile store of the last drag tile, the scribe arms of the final switch as separate case groups (the original's decision tree: pivot 324, 190..194, tables 66..177, 301..322 and 325..358; tools/compiler-internals/switch_split.py), the brazier's address-taken cost locals scoped to its arm (tail calls). Left: the flag's frame and animation live in the brazier's two stack slots in the original (one shared pair loses the heads arm's tail call), register pieces of buildingPlacementFail and the last drag tile in the preview code, x and offsetX swapped in the tent preview, push 0x15 hoisted over the moat command arms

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

## Still open

1. **The flag block (0x4465c0): `first` and `second` are memory variables in the original**, in the two frame
   slots of the brazier's cost locals (`mov [esp+0x10], 9`, `mov [esp+0x14], 0x4c; jne; mov [esp+0x14], 0xc9`,
   `mov [esp+0x14], eax` for the height). Ours keeps them in registers (one spilled), so tile and the two offsets
   sit in other registers.
   - One pair declared in the block that encloses the flag, heads and brazier arms: the flag block matches up to
     a register permutation (tile edi/ebx), the frame stays 8, but the heads arm's `jmp nextRandomNumber1`
     becomes `call; ret` (kind 0.9940, delta 10 against 6: not taken). At function level all three tail calls go.
   - A second pair in the flag arm, kept in memory by dead address-taking, `volatile`, or a real call: frame 16,
     every epilogue differs. MSVC does not share the slots of address-taken locals of sibling scopes.
   - `PpCallRetToJmp` (0x10c5cef0) refuses when `PpLookForLocalRefs` (0x10c5db10) finds a frame local in the
     call's reference list, and the list holds the address-taken locals in scope at the call. So in the original
     the heads call is outside the scope of the pair while the flag and brazier arms are inside it. No source
     shape found for that: the heads test sits between the two in the compare order.
2. **Register pieces in the preview code (0x445d64 .. 0x445f37).** With `y` in eax as in the original, ours
   additionally keeps `buildingPlacementFail` in edx (`mov edx, [fail]` before the `leftClickState` jump) and the
   last drag tile in ecx on the path that skips the pitch tile; the original compares both against memory. In
   the tent preview x is in edx and offsetX in ecx (original: ecx and edx). Declaration order of x / offsetX /
   offsetY changes nothing. The form of `place` (flag with or without else arms) changes nothing.
3. **Moat command arms (0x4462ec .. 0x446351).** The original has `push 0x15` in each of the three arms (in the
   third after the `setne`); ours hoists one `push 21` above the first `jne`. `?:`, a local, and a separate
   return per value for the third arm change nothing or make it worse. Idea: the third arm must not start with
   the push when the late head merge runs; try the first two arms as one `if / else if` with a shared call.
4. `call esi` (timeGetTime) shows as a difference in quick_diff only; the listings are equal.
