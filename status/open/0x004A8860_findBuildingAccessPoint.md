# findBuildingAccessPoint (0x004A8860)

- Score: **79.7%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp`

## Status line

building pointer adds base (add r,G), registers rotated (building/yOffset/height); vanishing tests found by the sweep

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/findBuildingAccessPoint.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Pointer-free form (2026-12-24)

79.7 -> 88.4; the unit compile is the original's code with ebx and ebp swapped.

- Every building field through `DAT_BuildingsState.buildings[buildingID]` (no `building` pointer) gives the
  original's `[ebx + G]` addressing, but then the global `DAT_TempXOffset` (key 62) takes ebp before the
  building offset (`c18`, key 51) and is read from a register. One of the two vanishing tests now compares a
  building field (`widthOrHeight == 87654321`); the offset's key rises above the global's and the global is read
  from memory again (`color_probe.py --uses`).
- The declaration order of the eight locals at the top came from a hill climb over permutations
  (`tools/compiler-internals/order_climb.py SRC VARIANT FIRSTLINE N OUTDIR`: every swap and every move of one line, scored by
  sd.py rows with stack offsets): x, y, validCount, size, foundation height, unit area, unit owner.

Left: yOffset (`c38`, key 106) is served before the building offset (`c19`, key 63) and takes ebx; the
original has the offset in ebx and yOffset in ebp. More vanishing tests on building fields (four arms, or both
tests on fields) did not move the offset's key; both tests on fields break the code.

## Serve order trace (2026-12-24, scratch `fba`)

`color_probe.py` full trace: first round serves buildingTile, two temporaries, accessTile (esi), height (edi),
y, then yOffset (`c38`, key 106, CPRDONE ebx with every cost 0), the second loop's `i` (esi) and only then the
building offset (`c19`, key 63, ebp; its ebp cost is 15100). The offset has to be served before yOffset (or
yOffset made to prefer ebp).

Tried, all worse: three vanishing arms around the direction loop's `accessPoints[validCount][1] = buildingTile`
with tests on building fields (loop invariant, so no extra weight: same code, or arms not merged), on
`workers[i]` (keeps `i` alive: the loop loses its walking pointer), the outer arm test on `workers[validCount]`;
the accessTile statement in three arms to lower yOffset's key (tests on yOffset, n, accessibleIndex,
buildingX/Y, validCount, unitArea): the arms are not merged back (168-174 instructions).

`pressure_search.py --auto --target yOffset=ebp` (2026-12-24): 22 behaviour-preserving variants (swap, hoist,
commute, arms, orjoin); none moves yOffset (ebx, key 106) or closestDistance (ebp, key 51); several lower kind.
Sweeps (scratch folders `fba3`, `fba4`): three identical arms around each one-line statement with tests on
buildingID / unitID / validCount / closest / closestDistance (70 variants), and 20 other test variables for
either test of the existing arms at line 59: none beats the current form (0.8824); the building offset stays in
ebp and the TempYOffset copy in ebx (the original has them the other way round; a register swap only).
Arms around the defining declarations (lines 31, 32, 34, 39, 40, 46; tests on unitID, pResultTile, buildingID,
this; scratch folder `fba5`) are not merged away: 158-171 instructions.

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).
