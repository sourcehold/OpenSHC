# MenuItemActionHandler_InGameMenu_UnitSelectionAndControls (0x004348D0)

- Score: **70.3%**
- Source: `src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp`

## Status line

Register allocation and code layout differ; the 20 gotos left reach blocks the original shares, or leave a loop or switch where a break would run a test the original skips; outOfRange and setRallying have a memory home (address taken in dead code) as in the original; left: which constants hold registers (0, 1, 0x3d, 0x6b), 16 bytes short. See status/open

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/InGameMenu/MenuItemActionHandler_InGameMenu_UnitSelectionAndControls.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22: 68.0 -> 70.3, 76 -> 16 bytes short)

Done:

- `outOfRange` (bool) and `setRallying` have their address taken in dead code (`if (false) { keepInMemory(&x); }`,
  msvc-backend.md "A local with its address taken in dead code keeps a memory home"). The original stores
  immediates to `outOfRange`'s byte and compares the byte in memory; it reloads `setRallying` from the stack before
  each of the 16 exit calls. The same for `rangeChecked` changes nothing.
- One of the five `(-(uint)(x) & 0xfffff49b) + 2916` masks (the one after the fourth `selectionHasNoRangedUnits`
  call) is the conditional `x ? -1 : 2916`: the original has `neg; sbb; and; add` there. All five as conditionals
  fix the three missing `sbb` but lower the structure (kind 0.9706 -> 0.9483; the sites share tails). Per-site
  results (kind / delta): none .9706/34, 1st .9479/38, 2nd .9687/29, 4th .9690/29, 2nd+4th .9672/32.
- The two helper declarations move the unit's symbol numbers; `cmake/unit-padding.txt` gives
  HandleWallTerrainMouseDrag.cpp 60 so that LobbyscreenStartButtonClick (later in unit_002) stays at 100%.
  `real_shift_sweep.py OUT --unit src/OpenSHC/UI/MenuItems/InGameMenu/HandleWallTerrainMouseDrag.cpp --before`:
  shifts 58-61 are good, 62, 63 and 0 are not. Redo this sweep after adding or removing a declaration here.

Left (quick_diff kind 0.969, delta 29; `quick_diff.py SRC -s --sbs`):

- Which constants hold a register. In the first part the original has 0x3d in ebx, 1 in ebp and writes 0 as an
  immediate (`push 0x0`, `cmp [..], 0x0`, `test r, r`); ours has 0 in ebp, 1 in edi and 0x6b in ebx. Later the
  original has 0 in edi and 0x6b in ebx (`lea ebp, [ebx - 0x6a]` for 1). Nearly all `test` / `cmp r, r` and
  `xor r, r` differences follow from this.
- The other two missing `sbb` (first and second mask site).
- A `setne al` of ours at source line ~525 where the original branches.

Idea: the zero may be pinned by a byte use the original does not have in a register form, or more locals have a
memory home; probe locals that the original reloads after calls with a real `&x` call first.
