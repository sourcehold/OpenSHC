# chooseHusbandAndWife (0x00539DF0)

- Score: **90.4%**
- Source: `src/OpenSHC/Map/Units/UnitsState/chooseHusbandAndWife.cpp`

## Status line

Asm differs: ours loads unitType once (movzx, test cx, then movsx for the switch) where the original tests it in memory (cmp word, 0) and loads it again for the switch, which also frees ebx to hold DAT_00ee102c across the scan; a byte-sized test reproduces all of it (quick_diff 0.98) but is not the same behaviour, and ushort/bool/masked/pointer/volatile tests and a global-based switch keep the shared load

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/chooseHusbandAndWife.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/chooseHusbandAndWife.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/chooseHusbandAndWife.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_wed`)

Read as colouring: the original's unit type between the zero test and the switch is a value that got no
register (it tests the field in memory and loads it again), while the global of the last husband is held in
ebx across the scan; ours gives the type ecx and compares the global in memory. To take the type's register
away its key has to drop: three copies of the two-global `continue` test behind vanishing tests, as extra
blocks the type has to cross, do not merge (128 to 132 instructions against 117).

## Second look (2026-12-23, source unchanged)

Tests on the last-husband global that fall away (three identical arms around `++_womenCount;`,
`if (DAT_00ee102c > K1) ... else if (DAT_00ee102c > K2) ...`) do give that global a callee-saved register for
the scan, as the original has (`cmp unitID, reg` and the extra push): 118 instructions against 117, kinds 0.936
against 0.931. Not committed: every register of the scan is then permuted (max count ebx / husband ebp where
the original has ebp / ebx; unit ID edx, walking pointer ecx made with `add ecx, 0xb32` in place, type in eax),
and the type is still loaded once (`movzx; test ax, ax; movsx eax, ax`).

What the original has beyond that: the walking pointer is `lea edx, [ecx + 0xb32]`, so ecx (`this`) is not
reused, the unit ID is in eax, and with eax / ecx / edx taken the shared type load has no register and falls
back to two memory operands. Keeping `this` alive through the scan with vanishing tests (`(int)this > K`, or
`this->lostChimps == K` / `this->blockedMoveCounter == K` around `++_menCount;`) moves `this` to ebp and leaves
a spilled max count (120 instructions).

Next: find why the original's walking pointer does not take ecx (what is still live in ecx at the `lea`).
