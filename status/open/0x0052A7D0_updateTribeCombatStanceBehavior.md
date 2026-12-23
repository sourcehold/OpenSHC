# updateTribeCombatStanceBehavior (0x0052A7D0)

- Score: **92.8%**
- Source: `src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp`

## Status line

Counts, kinds, stack slots and every branch target equal (308 instructions). The ring slot is indexed by its expression at each use, the unit to attack is a second variable kept by a volatile read, and the two paths that end without the scatter-move check return there, as the original does. Left: registers in the scan loop (the slot address is in ebx in the original, ecx in ours) and one rotation step in the first idle loop

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/updateTribeCombatStanceBehavior.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   113 jl       ->    56 mov ecx, dword ptr [esp+N]         ours   113 ->    56 movsx eax, word ptr [esi + 0x2b8]  src 71
target  orig   173 je       ->   303 pop edi                            ours   171 ->   295 cmp word ptr [esi + 0x2a2], 0x0    src 167
target  orig   244 jl       ->   303 pop edi                            ours   242 ->   295 cmp word ptr [esi + 0x2a2], 0x0    src 210
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged)

Registers only, in the scan loop: the original keeps the ring slot address in ebx
(`lea ebx, [edi + ecx*2 + 0x1fc]`, used again by the clearing store at line 128) and the temporaries of the
team and path tests in ecx / edx; ours takes ecx for the address, the lowest free register, and the
temporaries then run through ebx. For the original's choice ecx has to be refused to the address.

(2026-12-21)

Two jumps (`je` at source line 167, `jl` at 210) land on `pop edi` in the original and on a compare in ours. They
follow from the known difference in the aggressive-stance scan (slot address and tribe offset hoisted
differently), not from a tail-merge partner. Nothing new tried this pass.

## Recovered from a cut-off agent (2026-12-22: 83.7 -> 92.4; delta 4 -> 0, kind 1.0, 308 instructions)

The agent ran out of usage before reporting. Its 28 variants were scored afterwards (one structural line each);
`n10.cpp` is applied: the attacker slot indexed in each expression (no slot local), and
`attackUnitID = *(int volatile*)&enemyUnitID;` as a second variable for the unit to attack. No analysis came
with it; the comment in the source is the agent's. Ranking of the best (unit compile; base: ratio 0.7362, kind
0.9805, delta 4):

| variant | ratio | kind | delta |
| --- | --- | --- | --- |
| n10, n11 | 0.9091 | 1.0000 | 0 |
| p5 | 0.7825 | 0.9968 | 0 |
| n4, n5 | 0.8590 | 0.9854 | 3 |

Left: registers only (ratio 0.91). The old best-raw copy is removed (this form scores above it).

## The agent's findings after it was resumed (2026-12-22: 92.4 -> 92.8)

**Two returns, a behaviour fix.** The `je` after `allUnitsReachedTheirDestination` and the `jl` of
`aggressiveStanceCounter < 60` land on `pop edi` in the original: it returns on those two paths without the
`pendingScatterMove` test. Ours fell into that test. `else { return; }` on `if (arrived)` and on
`if (*counter >= TCST_AGGRESSIVE_CHECK_TICKS)`. All 61 branch targets are now the original's
(`branch_targets.py`); these were the two rows this note used to attribute to the scan loop.

**What made the n10 form:**

1. The ring slot indexed by the expression at each use, no `index` local (delta 4 -> 2). The original hoists
   only `tribeID * 0x19a`, reloads it at the loop head and keeps 0x1fc as a displacement
   (`movsx eax, [edi+ecx*2+0x1fc]; lea ebx, [edi+ecx*2+0x1fc]`). A named index local pulls the field offset into
   the hoisted invariant (`tribeID * 0x19a + 0xfe`); the expression written out at the three uses leaves it as
   a displacement. No effect: a named slot pointer, `[(uint)index]`, a dedicated `ringIndex` local.
2. The unit to attack is a second variable (delta 2 -> 0). The original has a load and a store of the same slot
   in front of the idle check with eax live on the `jle` edge: a second variable packed into the dying first
   one's slot. A plain copy is removed by copy propagation, also at the head of both arms; the volatile read
   keeps it. Ruled out: re-reading the slot by expression (recomputes the `idiv`, delta 8), through a slot
   pointer (delta 5), sharing the scan variable with the idle loop's (delta 3-5), dead address-taking (frame
   0x14), the attack call written twice (not merged, delta 12).

## Still open

1. Scan loop: the slot address is `lea ebx` in the original, `lea ecx` in ours (candidate key 52, coloured ecx
   in round one); everything else in the loop follows. The original needs ecx taken by an interfering candidate
   served earlier. No effect: the `= 0` store duplicated into two or five else-arms; the sum order.
2. First idle loop: one rotation step off. Assigning `unitID2` first and `index` second fixes it (ratio 0.9383,
   four hunks) but puts the two `sub` in the other order (kind 0.9968): the cause is the number of temporaries
   in the distance block.
3. `cmp word [esi+0x5c], 0` against `cmp ..., bx` in the second idle check (one byte). `index = 0;` moved in
   front of `if (tribeSize > 0)` gives the immediate but swaps ebx and ebp through the function (ratio 0.78):
   the first idle loop's index is then served with a 600 charge on ebp whose origin is not resolved.
