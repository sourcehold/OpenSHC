# pathPlanningForTribe (0x004A79A0)

- Score: **95.5%**
- Source: `src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp`

## Status line

Structure, frame and stack slots as in the original: the start tile has a memory home (dead address-taking) so the doubled start tile is a value of its own in its own slot (byte offset into the 16-bit layers), the loop tests on tribeID and the arms around the WalkLayer store are gone so the tile and the start height share tribeID's argument slot; the ring loops read the queue element at every use (the original's dead lea). Left: in the first ring loop the height and the destination pointer swap ebx and ebp (register-only)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Ring loops (2026-12-24)

In both ring loops the original computes `lea eax, [esi + idx*4 + tilesQueue]` and overwrites it at once with
`mov eax, ecx` (a copy of the tile loaded into ecx for the height read): the address of the queue element is
left behind by a later read of the same element that CSE turned into a copy. Writing
`this->searchQueue.tilesQueue[this->searchQueue.readIndex]` at every use (no `_tile` local) gives exactly that
(327 instructions, delta 8 -> 4); `int const& _tile` gives the lea but reloads through it.

Still open:
- the doubled start tile in its own slot (see the status line). A byte offset variable
  (`*(short*)((char*)Layer + offset)`) with a dead address-taking gets its own slot but grows the frame by 4
  and the `y` arms stop merging; a dead address-taking of `_startTile` alone changes nothing.
- an extra `jmp` at the entry of both ring loops: ours loads the start tile into ecx in front of the loop and
  jumps past the reload at the loop top; the original loads it inside the loop only.

## Why the doubled start tile is folded (2026-12-24, FoldTooCheapDefs / CmdTooCheapDef / CmdCanFoldTooCheapDef read)

The candidate is `c2f` (`color_probe.py --uses --uses-stage 1`: lines 57, 126, 157; `FOLD num=34 id=2f`). Its
definition at `regalloc` is `lea t1238, [c33*2]; mov c2f, t1238`, both line 57; FoldTooCheapDefs merges such a
pair into one `lea` when the two instructions carry the same line (`(line ^ line) & 0xfff == 0`) and the `lea`
is the only definition of the temp. `CmdTooCheapDef` accepts only opcode 0x12 (`lea`) with a based `0x27c`,
indexed `0x27f` or base+index `0x27d` address, so any other definition, a second definition that differs
(`TupCmpInstrs`), a use as a plain value (not an address, outside the copy opcodes), or a use whose address
cannot take the `*2` (`CmdCanFoldTooCheapDef`: an already scaled index, or displacement on both sides) sets the
never-fold bit and keeps the value, as in the original (`add eax, eax` = `lea eax, [eax*2]`, spilled to esp+0x18).

Identical code (0.8624, 15 rows): an explicit byte offset local (`_startTile * 2`, `+ _startTile`, `<< 1`) used
as `*(short*)((char*)Layer + offset)`; the same with two vanishing arms holding different spellings of the
offset (the front end folds the test away); the CertainPathLayer store split over two or three lines (tuples
carry the statement's line).

A plain-value use through the existing vanishing tests (`_startTile * 2 > 12345678`, `_startTile + _startTile`,
either or both tests; scratch folder `pp3`) stops the fold, but the doubled tile is then recomputed at each use
(`lea eax, [ecx + ecx]`, 330 instructions, delta 4 -> 7) instead of being kept and spilled as in the original.

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

Two differing definitions through live vanishing tests (2026-12-24, scratch folder `pp4`): a byte-offset local set in
three arms on `(int)y` with `_startTile * 2`, `_startTile + _startTile` or `_startTile << 1` mixed, used for the
CertainPathLayer store and both BuildingLayer reads: identical code to now (the front end makes the spellings one
tuple, so the definitions compare equal and the fold still happens). Offset used for the store only: 330
instructions, delta 7.

Byte-offset local `_startOffset = _startTile * 2` used for the store and both BuildingLayer reads, with tests on it in
the existing vanishing arms (scratch folder `pp5`): in the `(int)y` arms 330 instructions / delta 7 (as `pp3`); in
the first `tribeID` arm 331 / delta 4, raw 0.8511: the fold stops but the offset is recomputed at each use
(`add eax, eax`, `lea eax, [ecx + ecx]`), never given the original's own slot; in the second `tribeID` arm
identical code to now.

Read-write barrier sweep (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement, scratch folder `rwb`): best raw behind the second loop's `_height` read (0.8654 against 0.8624) at lower kind (0.9817 against 0.9847); not taken.

Byte-sized vanishing tests (2026-12-24, `(char)(v) == n` in place of one existing test, scratch folder `byte`): the y tests byte-sized: 331 instructions; the tribeID tests: identical code.

### Doubled start tile in its own slot (2026-12-24, 79.9 -> 95.5, subagent, scratch folder `ag_pp`)

`if (false) keepInMemory(&_startTile)` gives the start tile a memory home (stored at once, reloaded at each use); with
`int const _startOffset = _startTile * 2` used as a byte offset for the first CertainPathLayer store and both
BuildingLayer reads, the doubled tile is no longer folded into [tile*2] (FoldTooCheapDefs) and takes its own slot
[esp+0x18]. The loop tests on tribeID (kept tribeID live) and the y arms around the WalkLayer store (no longer merge
once the tile is memory-homed) are gone. Unit 0.8624 -> 0.9786, delta 4 -> 0, kind 1.0, register-insensitive 1.0.
Left: ring loop 1 serves _height (key 28) before the destination pointer (key 26), so height takes ebx; in loop 2 they
tie and come out right. Ruled out: three-arm statements in ring loop 1 on many test variables (worse or unmerged),
loop tests moved to other variables, the offset address-taken.
