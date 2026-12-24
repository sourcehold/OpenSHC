# UpdateTrebutchetBuilding (0x0041F7C0)

- Score: **99.6%**
- Source: `src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp`

## Status line

the crew loop of UpdateBatteringRamBuilding (results read first, tile stores behind the height); left: the building ID global is loaded in front of the reload of employeeCount behind the copy loop (equal scheduler priority, IL order)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTrebutchetBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Sibling form (2026-12-24)

78.8 -> 99.6 by copying the crew loop of `UpdateBatteringRamBuilding` (100%): workerID first, the three
pathfinding results read into locals right after the call, the tile stores behind the height store. With that
loop the three-arm hacks on `owner` and the `attackWave` local were no longer needed (unit compile identical
without them) and were removed; the owner arms at the menu test had kept owner alive past its last use
(`mov ecx, edi` copy in front of `imul`).

Left (one row): behind the copy loop the original reloads employeeCount (`mov ecx, [esp+0x14]`) before loading
DAT_CurrentBuildingID into edx; ours the other way round. `sched_probe.py --all`: both loads are in their own
block with equal priority and keep IL order, so the allocator inserted them in that order (edx is the global's
register candidate reaching the menu test and the destroyBuilding call).

Both loads behind the loop are enter-loads on the loop exit edge (`enter_probe.py`, from 0x10b59681 =
`GrgAirlockEnterloads`), issued in ascending candidate number: DAT_CurrentBuildingID 0x2a, employeeCount 0x3a.
The original needs employeeCount's number below the global's. `real_shift_sweep.py --unit ... --before --nopdb`:
the ratio is 0.9746 at all 64 shifts, so it is not the TU symbol count. Unchanged numbers and code (2026-12-24):
locals for attackWave, the siege target, the tent counter; `j` for the copy loop counter; employeeCount declared
(with or without a read) at the top; `int const buildingID = DAT_CurrentBuildingID;` behind the loop for the
menu test and destroyBuilding (copy-propagated). Reading employeeCount before addUnitToNewTribe is worse (12 rows).

## Enter-load order behind the copy loop (2026-12-24, scratch folder `treb2`)

The last row: behind the copy loop the original reloads employeeCount before DAT_CurrentBuildingID. Both are
enter loads of re-split pieces, issued in candidate number order: the global's piece gets 0x2a, employeeCount's
0x3a. `color_probe.py` lists six folded cheap-def address temps (FoldTooCheapDefs; nums 0x25, 0x28, 0x29, 0x2a,
0x2c, 0x31). Their numbers go to `_FreeGlobs` and are handed out last-freed-first to new pieces: the global's
piece is the third new piece (0x2a), employeeCount's the tenth (a fresh number). With four or more extra
folded temps, employeeCount's piece would get a freed number below the global's. Named references to the
crew unit (`Unit& unit = ...units[workerID]`) or to the owner's PlayerData (the cows) add such temps but change
the code (24 / 10 rows against 7).
