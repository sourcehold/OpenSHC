# stopUnitIfNextToTarget (0x00534240)

- Score: **70.3%**
- Source: `src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp`
- Best raw score kept in `status/best-raw/0x00534240_stopUnitIfNextToTarget.cpp` (see its header and README.md there)

## Status line

Asm differs (counted: 56.6 since the shared flag, which is structurally closer: kind 0.950 -> 0.955, delta 4 -> 1; the 70.3 source is kept in status/best-raw). One flag for both searches gives the original's zero register (ebx: the first direction counter, also the 0 for the target and large-unit tests and the flag store); left: registers permuted (original _unitTile esi, unit pointer edi, direction ebx, _targetTile ebp; ours ebp, ebx, esi, edi) and the second search spills the unit's y where ours spills _targetTile; operand order, int/uint and declaration order of the locals measured identical

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/UnitsState/stopUnitIfNextToTarget.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22, source unchanged: 70.3%, delta 1, 99 instructions against 100)

The instruction streams are equal but for one stored-and-reloaded value, with a register permutation on top.

| value | original | ours |
| --- | --- | --- |
| target tile | ebp for the whole function | edi up to the first search, then memory (`cmp r, [esp+N]`) |
| unit pointer | edi | ebx |
| zero / first search counter | ebx | esi |
| unit tile | esi in the first search, stored once, reloaded into esi per outer iteration of the second | ebp, reloaded into ebp |
| y of the second search | loaded into ecx, stored, reloaded into ecx per outer iteration | stays in ecx |
| inner loop's loaded tile | ecx (which is why y is reloaded) | ebp |

So the original holds the target in a callee-saved register across both searches and has no register left for
the unit tile and the y in the second search; ours gives ebp to the unit tile's piece and keeps the target in
memory there. The missing instruction is the y's store.

`color_probe.py`: round one serves the second search's temporaries (eax 244, `_tile` edx 166, the inner counter
esi 104, the two matrix pointers edi 59 and ebx 49) and ends. The target (whole key -20) is then split; its
first-search piece (key 14) has edi and ebp legal and takes edi because ebp carries a charge of 1400; the unit
tile's piece (key 52, ebp only) takes ebp; the unit pointer (ebx only) ebx; the zero esi. If the target were
served unsplit, only ebp would be legal for it (edi, ebx and esi are taken in the second search) and the rest
would follow: unit pointer edi, zero ebx, unit tile and y spilled.

Tried, no change (identical code unless noted):

- `_found` declared at the top of the function (ratio 0.683, the store moves but the registers do not).
- The y as an `int` local, with or without a dead address-taking, read plainly or through the reference: the
  second `movsx` is lost (the load is shared with the first search); there is no call in the function, so the
  dead address-taking gives no memory home.
- A dead address-taking of the unit tile: identical code.
- The hit arm of the inner loop in three identical arms of two tests on the target: merged before allocation.

Next: a form that keeps the target one candidate with a key above the unit tile's piece, for example a use of
it in the block between the two searches, or the second search written so that the unit tile is not a
candidate there (read from the unit again).
