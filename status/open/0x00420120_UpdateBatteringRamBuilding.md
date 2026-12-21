# UpdateBatteringRamBuilding (0x00420120)

- Score: **83.9%**
- Source: `src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp`

## Status line

Register allocation differs: i has its address taken in dead code, so it lives in memory and the constant 0 keeps ebx across the worker loop (frame 0xc, loop as the original); left: unitID should hold ebp from the loop end to the end of the function (the copy loop counter then goes to the stack), and the height temp uses bx. See status/open

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateBatteringRamBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21)

Same function body as the other two siege workshops (UpdateSiegeTowerBuilding 0x0041FC90,
UpdateBatteringRamBuilding 0x00420120, UpdateShieldBuilding 0x004205B0); what works for one works for all three.
Measured on UpdateShieldBuilding.

The difference (see also msvc-backend.md, "What moves the zero's key: measured"): the original keeps the constant
0 in ebx across the worker loop and has `i` on the stack (`add esp, 0xc`); ours gives ebx to `i` (key 258) and
the zero (key 94) gets pieces only.

The lever that solved UpdateGranary (identical arms merged after allocation, which doubles a constant's uses)
does **not** work inside this loop. `color_probe.py unit_001.cpp --name UpdateShieldBuilding --uses --postspill`:

| variant | key of `i` | key of the zero |
|---|---|---|
| committed | 258 | 94 |
| `totalSizeOfPathPlan = 0; movementCooldown = 0;` in two arms (`workerID > 4`) | 142 | 1 |
| the same in three arms | 134 | 5 |
| `cachedState.generic = 0` in three arms | 190 | 23 |
| both of the above | 80 | -69 |

Branches inside the loop lower both keys (a key falls with every block the range crosses without a use), and the
zero falls faster than `i`. Three arms bring delta from 5 to 3 but the registers get worse (ratio 0.82 -> 0.65).

The whole loop in two or three identical arms (`unitID > 4`, `position > 4`): the loops are not merged back
(322 / 389 instructions against 259).

## Idea not tried

The zero needs about four more uses in the straight-line loop body, or `i` fewer. Uses that are duplicated
without a branch are needed: for example the same zero store written twice in a row to the same field (the
second is removed as dead only if that happens after allocation), or a store through an alias the compiler
merges late. Also not tried: duplicated arms outside the loop for the zero stores before and after it.

## Tried 2026-12-21 (after UpdateGranary reached 100%)

- The idea above, arms outside the loop: `currentEmployeeCount = 0` after the worker loop and
  `facingDirection = 0` each in two or three identical arms on `currentPlayerSlotID > 4` (alone and together).
  The code is byte for byte the committed one (ratio 0.8155, 256 instructions): no effect on the zero's key.
- Not tried yet, from UpdateGranary (msvc-backend.md, "Jump threading"): the AI test near the end
  (`currentPlayerFullIDArray[owner field] == -1 && currentAIArray[owner field] == 0`) as an inlined helper with an
  int parameter, and a second variable where the original re-tests a value. Check the original's listing for a
  scaled index there first.

## Second pass 2026-12-21: the two UpdateGranary levers, and what `i` needs

Measured on UpdateShieldBuilding, in its unit (the standalone compile gives the same code for this function).

- **Inlined helper for the AI test: not applicable.** The original shares the multiplied index there too
  (`add ecx, ecx` twice, `[ecx + array]`), as ours does.
- **Second variable / hidden assignment: nothing found.** The original has no re-tested value here.
- **What the original's `i` looks like:** `xor ecx, ecx; mov [esp+0x10], ecx` before the loop, used from ecx at
  the loop head, reloaded from the slot after the calls. The copy loop's down counter uses the same slot, and
  unitID sits in the next one. ebx holds the zero from the function entry to the copy loop, lent to the height
  temp once (`movzx bx`, then `xor ebx, ebx`).
- **Proof that `i` is the only obstacle:** with `int volatile i` the zero takes ebx for the whole loop
  (`mov word ptr [..], bx` three times, `mov [esp+0x10], ebx`). Volatile itself is no solution: 263 instructions,
  reloads of the building ID, no forwarding of `i` (kind 0.9157).
- **No way found to give `i` a memory home without volatile.** All byte-identical to the committed code:
  `(void)&i`, a pointer or reference to `i` (also with every access through it), `int index[1]`, a struct or
  union member as the counter, one `i` for two or three of the loops (declared at the top or before the loop),
  the loop as `while`, `do/while` behind an `if`, `for (;;)` with `break`, or a label and `goto`. The compiler
  turns all of them into the same register candidate.
- `pressure_search.py ... --auto --target "i=mem,#0=ebx"`: 45 rewrites, none moves either candidate. One raises
  the structure score without touching the allocation: `workerID` declared before `x` (kind 0.9553 -> 0.9631,
  raw quick ratio 0.8155 -> 0.7883, size unchanged at 1135 against 1139). Not taken: no size gain, raw lower.
- The final copy loop (`short i`, `(int)` cast on the bound, `!=`, the bound re-read, `do/while`, a second
  down counter): all the same or worse. The original's second `movsx` of the count is a reload of a spilled
  value, not a source difference.
- Reading `ALG_ResultY` into a local before the stores (as tile and X): kind 0.9553 -> 0.9398. In the original
  tile, X and Y are loaded before the first store, but that order is the scheduler's.

Where this stands: in the first colouring round `i` (key 258) is served before the zero (94) and takes ebx, the
last register that survives the calls. The zero needs four more uses inside the loop (42 each) or `i` has to lose
about 165. Neither the source forms above nor identical arms do that. Next thing to read in c2 is how `Spillcosts`
weights a reference (why an in-loop reference of `i` counts 52 and one of the constant 42), with `color_probe.py`
on a probe file that has only this loop.

## Third pass 2026-12-21: why `i` outranks the zero, and what flips it

The allocator's key (`Spillcosts`) multiplies each reference by the number of candidates referenced in the same
basic block (msvc-backend.md, "The colouring key counts the other candidates in the block"). The worker loop
body is one block of about 21 candidates, so every reference there is worth 42; `i` has more of them than the
zero. Block boundaries change that. Keys from `color_probe.py` (scratch `shield2/keys.sh VARIANT.cpp`):

| variant | `i` | zero | result |
| --- | --- | --- | --- |
| committed (workerID before x) | 258 | 94 | `i` in ebx |
| `++i` in identical arms on `currentPlayerSlotID > 4` | 122 | 82 | `i` in ebx |
| that, and the `workerID[i]` read in identical arms | 13 | 53 | zero in ebx; `i` only in memory (`add [esp+0x10], 1`), one arm jump left |
| `x` in arms + `resetUnitMovementState(workerID)` in arms | 18 | 29 | zero in ebx, frame 0xc, loop end as the original; unitID loses ebp, kind 0.9496 |
| `x` in arms + the last two stores in arms | -9 | 31 | zero in ebx, but those arms do not merge (ax / cx) |

None is committed: structure is lower than the committed form (kind 0.9631, delta 5). They show the direction:
the zero wins as soon as the references of `i` are outside the big block. The original's loop has no branch
that would make such blocks, so its source form is still unknown. Not a boundary (keys unchanged): a call, the
`% 16`, a `continue`, a force-inlined helper for the placement part, single-store arms.

Next: find which construct ends a block for `Spillcosts` without leaving a branch (read `FgBuildBasicBlocks`
0x10b272c0 for the tuple kinds that end a block), then look for it around the `workerID[i]` read and the
increment. After that unitID has to keep ebp from the loop end to the end of the function.

## Fourth pass 2026-12-22: solved for `i` (71.9 -> 83.9 tower and ram, 73.7 -> 83.3 shield)

`i` has its address taken in a call that is never run (`if (false) { keepInMemory(&i); }`). It then has a
memory home, is reloaded after the calls, and ebx stays with the zero: frame 0xc, the worker loop's start and
end as the original (msvc-backend.md, "A local with its address taken in dead code keeps a memory home").
Together with `microYPosition` set between `y` and its copy: kind 0.9826, delta 3. Shield has the original's
size slot now; tower and ram are 3 bytes short (1150 against 1153).

What is left (`unitqd.py SRC -s`):

1. **unitID and ebp.** The original loads unitID into ebp at the end of the loop body (`mov ebp, [esp+0x14]`,
   then `mov word ptr [..], bp`) and keeps it there to the end of the function. Ours loads 16 bits into cx for
   the store and reloads unitID at the loop exit; after `addUnitToNewTribe` ebp goes to the converted employee
   count and the copy loop counter, where the original has those in edx and on the stack
   (`sub dword ptr [esp+0x10], 1`, in `i`'s slot) and the building ID in edi instead of edx.
   In the colouring unitID (key 79) is refused in the first round (it meets all four callee-saved holders in
   the loop), and the count temp (60) and the counter (47) then take ebp.
2. **Stack slots:** the original has `i` at 0x10 and unitID at 0x14 (employee count later in unitID's slot);
   ours has them the other way round and a slot of its own for the employee count at 0x18 next to owner.
3. **Height temp:** `movzx bx` in the original (tile, X and Y occupy edx, eax, ecx), `movzx dx` in ours with the
   X read after the tile stores. Reading X, or X and Y, before the tile stores does not change it.

Tried for 1 without effect: one `i` for the worker loop and the copy loop (worse: 261 instructions).
