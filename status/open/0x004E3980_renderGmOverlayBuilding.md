# renderGmOverlayBuilding (0x004E3980)

- Score: **94.8%**
- Source: `src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp`

## Status line

the health bar keeps the building type in a register where the original reads the field again before five of the six compares, and the armory's slot search adds to slot in memory where the original has it in edx; both match when computeHealthPercentage is visible to the unit and the health bar reads the field each time

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/ViewportRenderState/renderGmOverlayBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    20 jle      ->    35 xor ebx, ebx                       ours    20 ->    36 movzx eax, word ptr [ebp + G]      src 65
target  orig    22 jge      ->    35 xor ebx, ebx                       ours    22 ->    36 movzx eax, word ptr [ebp + G]      src 68
target  orig  1526 jmp      ->  1530 mov dword ptr [esp+N], ecx         ours  1527 ->  1532 mov dword ptr [esp+N], edx         src 805
target  orig  1536 je       ->  1565 mov eax, dword ptr [ebp + G]       ours  1537 ->  1565 mov eax, dword ptr [ebp + G]       src 813
target  orig  1538 jne      ->  1565 mov eax, dword ptr [ebp + G]       ours  1539 ->  1564 mov ecx, dword ptr [esp+N]         src 813
target  orig  1567 je       ->  1597 mov eax, dword ptr [ebp + G]       ours  1597 ->  1625 mov eax, dword ptr [ebp + G]       src 829
target  orig  1570 jne      ->  1597 mov eax, dword ptr [ebp + G]       ours  1599 ->  1625 mov eax, dword ptr [ebp + G]       src 829
target  orig  1599 je       ->  1629 mov ecx, dword ptr [ebp + G]       ours  1627 ->  1654 mov ecx, dword ptr [esp+N]         src 837
target  orig  1602 jne      ->  1629 mov ecx, dword ptr [ebp + G]       ours  1629 ->  1654 mov ecx, dword ptr [esp+N]         src 837
target  orig  2209 ja       ->  2223 cmp ebx, 0xa                       ours  2191 ->  2205 mov eax, 0x51eb851f                src 1179
target  orig  2213 jmp      ->  2223 cmp ebx, 0xa                       ours  2195 ->  2205 mov eax, 0x51eb851f                src 1182
target  orig  2215 jmp      ->  2223 cmp ebx, 0xa                       ours  2197 ->  2205 mov eax, 0x51eb851f                src 1186
target  orig  2217 jmp      ->  2223 cmp ebx, 0xa                       ours  2199 ->  2205 mov eax, 0x51eb851f                src 1189
target  orig  2219 jmp      ->  2223 cmp ebx, 0xa                       ours  2201 ->  2205 mov eax, 0x51eb851f                src 1192
target  orig  2221 jmp      ->  2223 cmp ebx, 0xa                       ours  2203 ->  2205 mov eax, 0x51eb851f                src 1195
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 86.8 -> 87.2; delta 90 -> 15, kind 0.9590 -> 0.9778; 48 bytes short)

Three edits: `slot` gets a dead address-taking right after `int slot = 0;`; the granary loop uses its own plain
`granarySlot`; `(slot == image3Slot)` in the armory.

**The zero register.** The original keeps 0 in edx from the top through the jump table into every case head
(`cmp eax, edx` about 38 times, `mov [RenderedUnitOwner], edx`). The function runs 39 re-split rounds; the
whole-function zero (key -1078) never colours and what remains are pieces. The piece that spans the dispatch
and the case heads has 48 references and benefit 1: a zero stored to memory counts +1, the enter-load -1,
compares against 0 count nothing, and at 0 the piece is spilled. With `slot` plain, the piece has one store and
is spilled; with `slot` memory-homed, `slot = 0` is a second store and the piece survives. `slot = 0` must stay
where it is: moved into the armory `for`, the store comes from slot's own register and the piece is lost. This
reverses the older line in msvc-backend.md ("moving slot's initialisation to its loop changes nothing"): the
lever is the memory home.

The original's armory treats `slot` as memory-homed (`mov [esp+0x34], edx` in front of the loop,
`cmp [esp+0x34], eax`); the granary loop has no store in front of it, hence its own local.

## Still open (after this pass)

1. The zero and `param_4` trade registers: ours has the zero in ecx and loads `param_4` at the loops; the
   original loads `param_4` into ecx at entry and has the zero in edx. Knock-on: where the slot store sits,
   `image3Slot` in memory in the orientation switch (original `lea edx, [eax+2]`), `offsetY` stored per arm.
2. Armory sums: the original computes `(yUnk - height) + offsetY - 15` with a `mov edx, esi` copy and the
   offset loaded afterwards; spelling has no effect.
3. Health bar: the original reloads `buildingType` before each of the six `!=` compares, always into ecx. Casts,
   comma assignments, a volatile read (`mov r16, word ptr`, rotating registers: the wrong kind) do not give it.
4. `healthImage = computeHealthPercentage(...) / 10` in front of the offset switch puts the division where the
   original has it, but is worse while item 3 is open (scratch `ag_gmoverlay/v16.cpp`).

`color_probe.py --uses --uses-stage 8` shows the first re-split round; set `OPENSHC_USES_NTH` to the number of
`CK 8` lines to see the final pieces.

## Armory offset selection as if / else (2026-12-24, 92.3, source unchanged; scratch `rgo`)

The build's diff shows the original selects the armory offsets with both arms writing all three values:
`cmp ecx, 0x20; jge` / `mov edx, [originY]; mov ecx, 0x68; mov [offsetX], -10; jmp` /
`xor edx, edx; mov ecx, 0x1c; mov [offsetX], edx` / join: `mov [gmID], ecx` ... `mov [offsetY], edx`.
Ours sets the defaults in front of the compare. Written as `if (shownImage < 32) { ... } else { ... }` in all
72 statement and declaration orders: unit ratio 0.9485-0.9493 against 0.9646, 2361-2363 instructions against
2367 (original 2373), so not taken while the zero register in front of it differs.

Also without gain: dropping one of the two `slot = 0` stores, a separate armory counter, the loop as `while`
(9 variants). The original stores the live zero (edx) as the armory loop's start value without a fresh `xor`.
The symbol count has no effect on this function (unit_069, all 64 shifts).

## Arms on `slot` in the armory (2026-12-24, not taken: 91.8 against 92.3)

Sweep of three vanishing arms around six armory statements with four test variables (scratch `rgo/sl3`,
compared with `--sbs -s`: base 135 rows). Best: arms on `slot` around `overlayGmID = GID_ANIM_GOODS`, 122
rows in the unit compile. In the build: raw 91.8, normalised 65.2 -> 81.4, 163 real differing rows against
189, but one compare of the arms does not vanish (`cmp ecx, 12345678` stays in front of the offset test) and
the two stack slots (`slot` at 0x34, the GM id at 0x30 in the original) are still exchanged. Not committed.
`reg_scores.py --whycost param_4` (scratch `rgo/why.txt`): `slot` takes edx because param_4 pins ecx (3000).

## Health bar: a reload per compare (2026-12-24, no form found; scratch `rgo`)

The original has `movzx ecx, word [buildingType]; cmp cx, K; je` six times, with nothing between the compares
that could change the field. None of these gives it (unit compile; base kind 0.9861, delta 8):

- the field read directly in every compare, with casts through ushort / int / the type, or through an inline
  function: one load, kept (delta 10);
- volatile reads (`ushort volatile`, `BuildingTypeShort volatile`, with casts): six loads, but `mov r16`, and
  the instruction count becomes the original's 2373 (kind 0.9836, delta 16);
- a scratch local assigned in every compare: folded; the same scratch written through a pointer to it: the
  stores vanish and every compare re-extends the cached value (`movzx edx, ax`), which gives the original's
  counts (2373 instructions, delta 4) with the wrong operand, and a lower ratio;
- a dead store through a pointer in front of every compare (to kill the load): removed before it matters;
- a pointer local to the field, plain or with a dead address-taking: one load.

The store-through-a-pointer lever that works in giveTribeAnInstruction (a real store that may alias) has
nothing to attach to here.

### What the reload per compare is in c2 terms (2026-12-24)

`FoldTooCheapDefs` (0x10b0da80) folds a candidate back into its uses when its only definition is "too cheap":
`CmdTooCheapDef` (0x10c24990) accepts a plain same-size load (opcode 0x12) from `[reg]`, `[reg+disp]` or
`[reg+reg]` whose registers are candidates. In our trace (`rgo/color.txt`) `healthBarType` is looked at
(`FV num=e3 ... defop=c3`) but its definition is a zero-extending load (0xc3), so it is marked never-fold; the
four candidates that are folded all have `defop=12`.

So the original's `movzx ecx, word [type]; cmp cx, K` six times reads as: a 16-bit candidate defined by a plain
`mov r16, word [type]`, used by six separate `movzx r32, r16` extensions (one per compare), folded into each.
Ours has the candidate shared with the read at line 1164 (`movzx; movsx` for the height table index), which
makes the definition a `movzx`, and one extension for all six compares.

Half of it can be had: a scratch short written through a pointer in every compare gives the six separate
extensions (`movzx edx, cx` each, variants `z0`..`z2b`), but the cached register is still the one loaded at
1164. Not found: a form that keeps the line 1164 read apart from the later ones (memory homes for the bar
offsets do not kill it; assigning the type to a local of four types in every compare is folded).

## Health bar solved with a memory barrier (2026-12-24, 92.3 -> 93.3; delta 8 -> 3)

`_ReadWriteBarrier()` (compiler intrinsic, declared with `#pragma intrinsic`, no header) emits no code and
makes the optimiser assume memory changed. Written as
`(healthBarType = <field>, _ReadWriteBarrier(), healthBarType != K)` in each of the six tests:

- barrier in front of the read only: the load is not reused, but folds into the compare
  (`cmp word [type], K`);
- barrier between the load and the compare: the load cannot fold either, which gives the original's
  `movzx ecx, word [type]; cmp cx, K` six times. kind 0.9871, delta 3, 2372 instructions, raw 93.3.

`_ReadBarrier` behaves the same, `_WriteBarrier` does nothing here. Left of the movzx count (23 of 25): the
two reads behind the health percentage call.

Follow-up (93.3 -> 93.4): the type read again behind a barrier in front of the granary / armory test (the
original loads it into eax there; ours had kept it in a stack slot). kind 0.9878; the delta goes 3 -> 4
because the slot's store and reload had been standing in for two other mov the original has. Worse in the
unit compile and not taken: a barrier in front of the first test's load (so the line 1167 read stays apart),
and the switch read through the local with a barrier.

## Armory sums: operand order (2026-12-24, no form found)

Original `mov edx, esi; sub edx, ecx; mov ecx, [offsetY]; lea edx, [edx+ecx-0xf]` (the position parameter
first, the offset last); ours starts from the offset (`mov edx, [offsetY]; sub edx, ecx; lea ecx,
[edx+esi-0xf]`), the same for x. c2 sorts the operands of an associative tree in `FactCanonSort` (0x10b26860)
by a key taken from the operand's symbol record (`(sym+0x14)->+0x10` when that record's type byte is 2, else
0; sub-expressions by `OptNodeComplexity`), so the spelling does not matter.

Same code: seven spellings and groupings; the two offset locals declared at four places at the top of the
function in both orders; an early first reference to them (dead or real); the 15 as a linker-resolved
constant. Worse: the offsets with a memory home (delta 22-34, also without the barrier), the first half of
the sum behind a barrier (13-26 instructions more).

Next: read what `(sym+0x14)->+0x10` is (dump it for yUnk, xUnk, offsetX, offsetY in our build) to see which
property puts the parameter in front in the original.

## Armory sums: the order comes from front-end symbol numbers (agent pass, 2026-12-24; scratch `ag_rgo2`)

`FactCanonSort` sorts the operands by descending key (stable; comparator 0x10bb6490). For a user variable or
parameter the key is `OptNodeComplexity` = `0x10000 | OptHashNode`, and the hash comes from the symbol's
front-end number (`sym+0x1c`): `number * 32` below 0x800, wrapping there
(`((n & 0x7ff) << 5) ^ (n >> 11)`); compiler temporaries (kind 3) hash `(number & 0x3ff) << 6`. Parameters
are numbered 2..5 (`yUnk` 3, `xUnk` 4), locals and temporaries per function by the front end; declaration
place and names have no effect.

Probe (`factsort_probe.py`), current source: `offsetX key=1a5a0 id=52d`, `xUnk key=10080 id=4`: every local
numbered below 0x800 sorts in front of a parameter, so no spelling can give the original's order. For the
original's order `offsetX` / `offsetY` must be numbered 0x800..0x803, where the hash wraps to 1, 0x21, 0x41:
the original had about 0x2d3 more front-end symbols in this function in front of these two locals.

A dead zero-initialised local takes one symbol number and no code. With 403 of them in front of
`int offsetX = 0;` and 132 behind `int offsetY = 0;` (variant `ag_rgo2/pad132.cpp`) all four armory sums are
the original's: unit ratio 0.9663 -> 0.9825, kind 0.9878 -> 0.9960, but delta 4 -> 7 (the armory's missing
mov no longer hide five extra mov of the orientation switch) and the build gives 93.3 against 93.4
(normalised 69.2 -> 85.4; the function is 16 bytes longer than the original). The count behind matters too:
it shifts c2's temporary numbers, which flips the granary sums (clean ranges 11..40 and 75..200) and three
reload orders in renderMap, the other big member of the unit (period 64; 132 keeps renderMap at 79.1).

Not committed: it puts several hundred padding locals into the source, the build score does not rise, and
the counts move with every change to this function or its unit. The finding itself matters more than the
variant: operand order here (and the reload orders in renderMap) depend on how many symbols the front end
has numbered, which the original source evidently had many more of.

Same code as the current source: `__forceinline` helpers for the sums, local copies of the parameters
declared behind the offsets, moving `image`'s declaration, pad name length.

Tools in `ag_rgo2`: `factsort_probe.py FILE --name FUNC` (PRE/POST operand lists with key, number, name),
`exact.py VARIANT...` (compiles the unit with the exe build's command line and hashes both functions' code:
unitqd.py does not reproduce renderMap's state), `sites.py`, `bindiff.py`.

Committed after all (2026-12-24) as a structural trade, counted 93.3: `pad132.cpp` (403 pads in front of the
offsets, 132 behind, as `SYMBOL_PAD_*` macros in the .cpp). The 93.4 source is in `status/best-raw`. If this
function or its unit changes, re-check the two counts with `ag_rgo2/factsort_probe.py` (the offsets must be
numbered 0x800 / 0x801) and `ag_rgo2/exact.py` (renderMap's reload orders).

## Armory solved: if / else offsets, one plain `slot`, arms on `slot` (2026-12-24, 93.3 -> 98.9; scratch `ag_rgo3`)

8450 bytes against the original's 8458 (was 8474); 8 differing rows of 2377 left, all in the health bar.

1. **Offsets as if / else.** The three default assignments between the slot chain and `if (shownImage < 32)`
   stopped jump threading, so `shownImage` got a stack home and five extra `mov`. Both arms now write all three
   values in the order GM id, x, y (order y, id, x is worse). The earlier "worse in 72 orders" no longer holds
   with the symbol padding in place; the offsets still number 0x800 / 0x801 (numbered at the first assignment).
2. **`slot` as one plain variable.** No dead address-taking, no zero at the function top, no separate
   `granarySlot`. The armory then starts from the live zero register and the slot / GM-id stack slots agree.
   This shifts renderMap's reload orders: only 131 or 132 back pads keep its exact hash.
3. **Armory loop counter in a register.** `InsertAdditionalSplits` (0x10b15d50), in block mode (three or more
   uncolourable candidates, 100 or more blocks), groups connected blocks that share a free register into
   regions and cuts every uncolourable candidate at the region borders. `slot`'s piece ran from the loop
   through the chain and collided with `image3Slot` in edx. Three identical arms behind two tests of `slot`
   around `image3Slot = 0;` (tests and arms vanish) give the original's loop, exits (`add edx, k`) and single
   store. Tests on `param_4`, `image1Slot`, `frame` or `tileIndex` give the same code; a test on `image3Slot`
   leaves a `cmp`; a test on a global breaks the function. Probe: `ag_rgo3/split_probe.py`
   (`IAS`, `NEWG`, `JOIN`, `BSPL`, `IASONE` lines).

### Still open: health bar (8 rows, the missing 8 bytes)

- Height table read: original `movzx eax, word [type]; movsx eax, ax`, ours `movzx edx; movsx eax, dx` with dx
  reused by the first of the six tests; one rotation step follows (`mov edx, [esp+0x2c]` against ecx).
- Switch read behind the health call: original `movzx eax, word; movsx eax, ax`, ours `movsx eax, word [type]`.

Tried (exact compile against the original's bytes, `ag_rgo3/od.py`; this form is 0.9968):

- barrier in front of the first test's load: the height read folds to `movsx r, word [m]` (0.9754);
- barrier between a named local's load and the table index: right instruction pair and 8458 bytes, but
  reload and operand orders change downstream (0.9771);
- the switch through the local with a barrier: `healthImage` loses ebx (0.9644 to 0.9794);
- `_ReadBarrier` the same; `_WriteBarrier` changes nothing for reads; five cast spellings of the index fold;
- one short local for heights, tests and switch without barriers: one load kept in a register;
- vanishing arms on the height local around a zero store plus the first-test barrier: the original's
  `movzx eax; movsx eax, ax`, exactly 8458 bytes and 2377 instructions, but the bar's zero moves from ecx to
  edx and cascades (40 rows, 0.9865).

## The present text

It has neither the barriers nor the three arms on `slot` nor the padding symbols described above; the sections above
are about the text of f7181e1af1 (98.9%). The named locals in front of the armory give its four sums the original's
order. The health bar's reloads and the armory's loop counter come when computeHealthPercentage is visible to the unit,
and the function then reads 100.
