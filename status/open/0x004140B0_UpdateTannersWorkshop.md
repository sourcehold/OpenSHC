# UpdateTannersWorkshop (0x004140B0)

- Score: **81.6%**
- Source: `src/OpenSHC/Map/Buildings/UpdateTannersWorkshop.cpp`
- Best raw score kept in `status/best-raw/0x004140B0_UpdateTannersWorkshop.cpp` (see its header and README.md there)

## Status line

(counted: 71.9 since the size-exact form, states 2 and 4 in one branch and states 6 and 8 jumping to the shared blend store: 1646 bytes against the original's 1638 (was 1694), so the next function lands on its address; structurally closer: kind 0.9379 -> 0.9652, delta 17 -> 4; the 81.6% source is kept in status/best-raw); left: the state 0 index is loaded movzx + movsx and compared in a register (the original: one movsx and a memory compare; an int local gives 1642 bytes, kind 0.9665, delta 5), and the shared blend store survives in state 9's decrement tail with the index load copied into states 6, 8 and 10, where the original keeps load and store together after the chain, falling into the done check (the label after the chain, an unsigned or int index copy and one store fed by a local all leave or worsen this)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTannersWorkshop.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTannersWorkshop.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateTannersWorkshop.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    74 jmp      ->   258 cmp edi, ebx                       ours    75 ->   181 cmp edi, ebx                       src 74
target  orig    93 jmp      ->   256 movzx eax, word ptr [esi + G]      ours    95 ->   180 mov word ptr [esi + G], ax         src 202
target  orig   143 jmp      ->   258 cmp edi, ebx                       ours   145 ->   181 cmp edi, ebx                       src 160
target  orig   153 jmp      ->   256 movzx eax, word ptr [esi + G]      ours   156 ->   180 mov word ptr [esi + G], ax         src 202
target  orig   172 jmp      ->   258 cmp edi, ebx                       ours   175 ->   181 cmp edi, ebx                       src 183
target  orig   175 jle      ->   258 cmp edi, ebx                       ours   178 ->   181 cmp edi, ebx                       src 184
target  orig   177 jmp      ->   257 mov word ptr [esi + G], ax         ours   188 ->   312 movzx eax, word ptr [esi + G]      src 207
target  orig   189 jmp      ->   256 movzx eax, word ptr [esi + G]      ours   204 ->   180 mov word ptr [esi + G], ax         src 202
target  orig   193 jle      ->   260 mov word ptr [esi + G], bx         ours   208 ->   183 mov word ptr [esi + G], bx         src 121
target  orig   242 jle      ->   260 mov word ptr [esi + G], bx         ours   257 ->   183 mov word ptr [esi + G], bx         src 103
target  orig   250 jle      ->   260 mov word ptr [esi + G], bx         ours   265 ->   183 mov word ptr [esi + G], bx         src 111
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_tan`)

Read from the original's code (0x4141be to 0x414530) and `regassign_probe.py`:

- **The original has the index test three times** (`cmp word [index], bx; jne; mov [blend], 31; jmp`): state 0
  at 0x4141f6 and state 9 at 0x41439f with the 31 from ecx, state 7 at 0x41431e with an immediate (behind a
  call). Only the decrement behind them exists once (0x4143b4, in state 9); states 0 and 7 jump into it. The
  blend store from the index (0x41451a) exists once, behind the chain. Ours has the index test once and the
  blend store four times: the reverse arrangement. That, not registers, is what keeps this function down.
- State 0 in the original: `movsx eax, [index]` between the mode compare and its `jne`, both table reads from
  eax, and the zero test on the field in memory. The index load is a rotation temporary there and in state 9
  (eax then edx for the frame in state 0, edx then eax in state 9; ecx holds 31), so it is not a named local:
  a named `int` gives the instructions but no rotation step, and every scratch register behind it is one off.
- Variants (all keep the state 0 test on the field): `int` index for the tables: the load and the compare are
  the original's, but the three index tests are then identical and are merged into one, with the frame arms
  flipped (`jle` for `jg`): unit ratio 0.866 against 0.821, delta 14 against 4, so not taken. The field read in
  both arms of the `?:` or of an if / else: one load per arm in different registers, no head merge. Table
  selected first, then indexed: a pointer select. Casts on the test (`(ushort)`, `!`): no effect on the merge.

`tailmerge_probe.py` on the `int` index variant shows which pass removes the tests. The jumps to the done check
are listed as: the blend store of state 10, the three decrements (9, 7, 0), then the three `blend = 31` arms
(0, 7, 9). The common-tail pass merges the decrements into state 9 and declines every pair of `blend = 31`
arms, as in the original. The tests disappear in the pairwise pass that follows, which merges every remaining
jump into the block that falls into the done check: in ours that block is state 9's decrement, because the
two-instruction blend store (`mov r16, [index]; mov [blend], r16`) has been copied into states 6, 8 and 10 and
no longer falls into the done check. In the original the blend store is one block
(`movzx eax, word [index]; mov [blend], ax` at 0x41451a, with `mov edi, 1` in front of it for the done case),
it falls into the done check, and the `blend = 31` arms keep their own jumps.

So the one open question is why ours copies the blend store into its three predecessors. The original's load
is a zero-extending `movzx eax`, ours a 16-bit `mov`; that is the only visible difference in that block.

Measured after that: zero-extending casts on the blend store change nothing (`(ushort)`, `(uint)(ushort)`); a
volatile read of the index in the blend store keeps the store as one block (scratch `v3_u3.cpp`: 371
instructions, kind 0.9664, delta 11), at the price of the building row being recomputed in front of it, and the
done check still follows state 9's decrement, so the tests of states 0 and 9 are still cut.

Added 2026-12-23 (automatic sweep): tests on `index` around a one-line store: fewer differing rows (87 -> 75)
but kinds 0.9652 -> 0.9531 and delta 4 -> 7. Not taken.
