# UpdateTannersWorkshop (0x004140B0)

- Score: **94.1%**
- Source: `src/OpenSHC/Map/Buildings/UpdateTannersWorkshop.cpp`

## Status line

left: the decrement shared by states 0, 7 and 9 (movzx, cmp, jle, add, jmp: 5 instructions) stands in state 0, in the original in state 9; all other differing rows are jump distances over that block (1638 bytes and 372 instructions, both as the original); which jump keeps the shared code, and the forms tried: status/open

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

## Shared store written in the source (2026-12-24, scratch `tan/g1..g4`)

Original references: the store `mov [blend], ax` at 0x414521 is reached by state 9's decrement (`add eax, -1;
jmp 0x414521`), the blend load at 0x41451a by states 6, 8, 10 (0x414265, 0x414360, 0x414403), `mov edi, 1` at
0x414515 by the four `frame <= 0` tests, and the done check at 0x414528 by the `blend = 31` arms of states 0, 7, 9
and state 9's `jle`. The block from 0x41451a to the `je` behind the done check is 22 bytes, over FgCodeMotion's
20-byte copy limit, and the label at 0x414521 sits inside it. In ours the late merge cannot produce this: the
common tail (`mov [blend], ax`, 7 bytes) is under the 21-byte minimum and the blend side has no credit
(`tailmerge_probe.py`: `keep=203 cut=187 declined` every round), so the decrement keeps the store.

Tried: `short newBlend;` at the top, the decrements as `newBlend = renderBlendStrength - 1; goto storeBlend;`,
and `blend: newBlend = animationIndex; storeBlend: renderBlendStrength = newBlend;` (all three states, or state
9 only; `int` too). The blend load becomes the original's `movzx eax`, ratio 0.821 -> 0.872, but kind 0.955,
delta 10, 34-37 rows against 28: the done check is still laid out behind another state (state 0 or 7), so the
blend block is short again and is copied into states 6, 8, 10 and the done path. Not taken.

## Where the done check loses its fall-through (2026-12-24, `tuple_dump.py --at initial,prelower,...`)

The original's layout: ... state 10, the bodies of states 2/4 and 1/3/5, then `mov edi, 1` (entered only by the
four `frame <= 0` jumps of states 6, 8, 10), the blend load, the store, the done check. Ours already at
`prelower` (and unchanged up to `final`): ... state 10, `doneWithBlend` / `blend` with the store ending in a
jump to the done check, then the 2/4 and 1/3/5 bodies, then the done check. The bodies (reached only from the
`||` tests) are moved between `initial` and `prelower` to just in front of the done check, so the blend store no
longer falls into it, and `FgCodeMotion`'s second loop (copy of a jump target of at most 20 bytes up to the next
branch, `csize` summed; read from the decompilation) then copies the short `mov ax, [index]; jmp` block into
states 6, 8, 10. In the original the 22-byte block (load, store, `cmp edi, ebx`, near `je`) stays whole.

No effect (identical code): the labels behind the whole if-chain (`goto checkDone` after the chain, or in every
arm and a final `else`), the blend code at the very end of the function with `goto checkDone` back, `frame` and
the two index locals at function scope instead of block scope. The text order is normalised away, so what puts
the bodies in front of `mov edi, 1` in the original is in its flow graph, not its layout. Worse: states 6, 8, 10
written plainly with their own `animationDone = TRUE` / blend store (delta 12).

### The pass that moves them (2026-12-24, read from c2.dll)

`dop2_InitialOptsAndSetup` calls `FgDFOReorderLoopRecog` -> `FgThreadDFOAndFreeDeadCode` (`GrInitDFOWalk`) +
`FgChangeNextToDFOEx`: the blocks are laid out in reverse postorder of a depth-first walk that visits each block's
successors in list order, and the list is [branch target, fall-through] as the front end built it (see `succs=`
in the `prelower` dump: an `||` test `je body` lists the body first, the last test, built as `jne next`, lists the
next test first). So `cmp 1; je body135` dives into body135 first, body135 finishes first and lands last, just in
front of the done check; body24 next; then the state 6..10 chain with `doneWithBlend` / `blend`. That is exactly
our `prelower` order. The original needs `doneWithBlend` / `blend` to finish before body135 in this walk.

The front end emits `if (c) goto X;` as an inverted branch over a separate `goto X` block (`initial` dump: line
127 `L29 = OPBRANCH; L56 = OPGOTO; doneWithBlend = OPGOTO`), so that form visits the fall-through first.
T1 (1/3/5 and 2/4 as five `if (state == n) goto bodyN;` lines, bodies behind the chain): body135 lands right
after the `cmp 5` test, ratio 0.7587, delta 6 - worse. Also worse: `newBlend` + `goto storeBlend` (g1-g4, 0.872
but delta 10; the done check then follows state 0's store).

Animation index read twice (2026-12-24, scratch folder `tan`): reading `animationIndex` from the building in
the frame lookup and again in the `== 0` test (an `int` local for the lookup, X2) gives the original's index
load (raw 0.821 -> 0.866), but state 0's `index == 0` code is then merged with state 9's and placed in front of
the done check (kind 0.9625, delta 4 -> 14). Not taken.

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

Negated test with the 1/3/5 body as the else (scratch folder `tan9`, `state != 1 && != 3 && != 5` or `!(... || ...)`
around the rest of the chain): the walk now visits the chain first, but the blend store is still copied into the
branches (line 167 in four places) and body135 still lands in front of the done check: 0.8075, kind 0.9519 (now
0.8209 / 0.9652).

## One store behind the states (2026-12-24)

The findings above describe the form with gotos. The present form has none:

- States 0 and 9 have one complete arm per game mode, each with its own frame test, like states 1/3/5 and 7.
  ecx holds 31 there, so both arms get the same scratch registers and the late merges join them into the
  original's single index load. State 0 is then the original's up to the decrement, and the three index tests stay.
- States 6, 8 and 10 put the index into `fadeStrength` and set `fadeIn`; `if (fadeIn)` behind the chain stores it.
  Every state reaches that `if`, also the 1/3/5 body, so the layout puts the store last, in front of the done
  check. The flag is known on every path: its tests are threaded away and leave no instruction. The value crosses a
  block, which gives the `movzx eax` of the original in all three states, and their equal tails are joined.
  Without the local (`blend = index` behind the flag) the load is `mov cx` and the decrement keeps its own store.

Compiled in the unit: 1638 bytes and 372 instructions, both as the original, every register right.

Left: the shared decrement (`movzx eax, [blend]; cmp; jle; add eax, -1; jmp store`) sits in state 0, the original
has it in state 9. All other differing rows are jump distances over that block. `tailmerge_probe.py` shows why: here
the store falls into the done check, so the late pass merges each decrement's own store into it first, state by state
in layout order. The jumps to the store are then listed 6, 8, 10, 0, 7, 9, and the first decrement keeps the shared
code. In the goto form the store ends in a jump; there the decrements are merged with each other at the done check,
where they are listed 9, 7, 0, and state 9 keeps the code. So in the original the store probably did not fall into the
done check yet when the decrements were merged.

Same machine code as the present form, so not worth repeating: the flag set to FALSE in the other states (before or
behind their code), the other polarity, a flag with three values, a second flag tested in front, an `else` with an
assignment behind the decrement, the old strength in a local, the state in a local, state 0 outside and the rest
of the chain with the store inside its `else`, and `goto` from the decrements (all, or state 9 only) past the store.
Worse: index test inverted (1621 bytes), the store in the `else` from state 2 or 6 on (1660 bytes).
The decrement written once behind the states with a flag of its own (`fadeOut`) is worse too: 1630 bytes without the
local (the decrement then stands in state 0 and the zero test is inverted), 1651 to 1684 bytes in the other orders.
`strength = blend - 1; goto store` in the decrements puts the block into state 9 and leaves one extra
`movzx eax, ax` (1641 bytes); not taken, it needs three gotos.

Read-write barrier sweep on the earlier form with gotos (2026-12-24, `_ReadWriteBarrier()` in front of / behind every
statement): best raw behind state 10's frame (0.8560, 378 instructions) at delta 8 and kind 0.9573 (4 / 0.9652 without);
not taken.

## Added by later sweeps on the earlier form of this function

State 0 index test as a fresh field read (scratch folder `tan10`): with a barrier in front (short or int index) or
without, state 0's tail is again merged with state 9's (delta 13-14, kind 0.935-0.957 against 4 / 0.9652).

## Further forms on the present source (2026-12-24, single-file ratio 0.9839 = the present form)

- The decrement through `fadeStrength` and `fadeIn` instead of its own store, with the value as `short`, `ushort`,
  `int` or `uint` (336 forms). One form puts the decrement into state 9 as in the original (0.9880): `fadeStrength =
  blend; fadeIn = fadeStrength > 0; if (fadeIn) fadeStrength--;` in states 0, 7 and 9. It costs a flag that is really
  computed (`xor ecx; setg; cmp; je`), 375 instructions and 1,645 bytes against 372 and 1,638. Not taken: the original
  has no flag there. The `int` and `uint` forms read 0.9812 at best.
- The states written with plain stores and no flag, as in the sibling functions that match (126 forms): 0.888 at best.
- `switch` for the index test, the flag test and the done test (200 forms): the same code or worse.
- The fade-out of states 0, 7 and 9 in a small inline helper: whole, its decrement only, or the store only, for each
  choice of the three states (70 forms): the same code or worse.

## Findings on the earlier match/function-order source (before the merge of reimpl/progress-627)

#### The pass that moves them (2026-12-24, read from c2.dll)

`dop2_InitialOptsAndSetup` calls `FgDFOReorderLoopRecog` -> `FgThreadDFOAndFreeDeadCode` (`GrInitDFOWalk`) +
`FgChangeNextToDFOEx`: the blocks are laid out in reverse postorder of a depth-first walk that visits each block's
successors in list order, and the list is [branch target, fall-through] as the front end built it (see `succs=`
in the `prelower` dump: an `||` test `je body` lists the body first, the last test, built as `jne next`, lists the
next test first). So `cmp 1; je body135` dives into body135 first, body135 finishes first and lands last, just in
front of the done check; body24 next; then the state 6..10 chain with `doneWithBlend` / `blend`. That is exactly
our `prelower` order. The original needs `doneWithBlend` / `blend` to finish before body135 in this walk.

The front end emits `if (c) goto X;` as an inverted branch over a separate `goto X` block (`initial` dump: line
127 `L29 = OPBRANCH; L56 = OPGOTO; doneWithBlend = OPGOTO`), so that form visits the fall-through first.
T1 (1/3/5 and 2/4 as five `if (state == n) goto bodyN;` lines, bodies behind the chain): body135 lands right
after the `cmp 5` test, ratio 0.7587, delta 6 - worse. Also worse: `newBlend` + `goto storeBlend` (g1-g4, 0.872
but delta 10; the done check then follows state 0's store).

Animation index read twice (2026-12-24, scratch folder `tan`): reading `animationIndex` from the building in
the frame lookup and again in the `== 0` test (an `int` local for the lookup, X2) gives the original's index
load (raw 0.821 -> 0.866), but state 0's `index == 0` code is then merged with state 9's and placed in front of
the done check (kind 0.9625, delta 4 -> 14). Not taken.

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

Negated test with the 1/3/5 body as the else (scratch folder `tan9`, `state != 1 && != 3 && != 5` or `!(... || ...)`
around the rest of the chain): the walk now visits the chain first, but the blend store is still copied into the
branches (line 167 in four places) and body135 still lands in front of the done check: 0.8075, kind 0.9519 (now
0.8209 / 0.9652).

Read-write barrier sweep (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement, scratch folder `rwb`): best raw behind state 10's frame (0.8560, 378 instructions) at delta 8 and kind 0.9573 (now 4 / 0.9652); not taken.

State 0 index test as a fresh field read (scratch folder `tan10`): with a barrier in front (short or int index) or
without, state 0's tail is again merged with state 9's (delta 13-14, kind 0.935-0.957 against 4 / 0.9652).

#### Flag behind the chain (2026-12-24, counted 71.9 -> 88.4, subagent, scratch folder `ag_tan`)

`int setBlend` (0 none, 1 blend store, 2 done + blend store) set by states 6, 8, 10; behind the chain
`if (setBlend) { if (setBlend == 2) animationDone = TRUE; newBlend = animationIndex; storeBlend: renderBlendStrength = newBlend; }`:
DFO reaches `mov edi,1`, the blend store and the done check through the 1/3/5 arm and lays them out behind it as the
original; jump threading removes the flag. State 0: int index, the == 0 test as a fresh field read. Decrements:
`else { newBlend = blend; if (newBlend > 0) { newBlend -= 1; goto storeBlend; } }` with `short newBlend`. Unit compile:
1638 bytes, 372 instructions, kind 0.9973, delta 2, `--sbs -s` one row (`sub eax,1` / `add eax,-1`). v5.cpp in the
scratch folder (`unsigned short newBlend`, `(short)newBlend > 0`) has kind 1.0, delta 0 but `add eax, 0xffff`, 1640
bytes. Ruled out for `add -1`: `+= -1`, `--`, `+ 0xffff` on signed types, an int with casts, a separate current
variable, decrementing the field directly, a volatile read, a dead third flag value. The full build shows a scratch
register rotation in the table reads that the unit compile does not (span 2: check symbol numbers with real_shift_sweep).
The `[G]+G` uiBuildingRotation row of the unit listing is not a reccmp difference (the field is a TileMapState member in
the original: its methods write it as [ecx+0x554940]).
Symbol shift sweep (real_shift_sweep --before on this file, shifts 0-63): the function's code is the same at every
shift (unit ratio 0.8898), so the build's scratch rotation (eax/ecx/edx of the table reads) is not symbol-count driven;
it is register-only. The structural difference left is `sub eax, 1` against `add eax, -1`.

#### add eax, -1 (2026-12-24, 88.4 -> 88.7, subagent, scratch folder `ag_tan2`)

`int const current = (unsigned short)renderBlendStrength; if ((short)current > 0) { newBlend = current - 1; goto storeBlend; }`
with `int newBlend` and `newBlend = (unsigned short)animationIndex` on the blend path: `x - 1` into another variable
than its operand is `lea t1, [t0 - 1]`, written as `add eax, -1` once both are eax (an in-place `-= 1` is `sub t0, 1`;
UpdateArmorersWorkshop shows the same). Unit compile kind 1.0, delta 0, 1638 bytes, `--sbs -s` no row left.
