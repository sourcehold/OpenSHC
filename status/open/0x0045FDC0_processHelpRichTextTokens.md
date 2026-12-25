# processHelpRichTextTokens (0x0045FDC0)

- Score: **99.6%**
- Source: `src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp`

## Status line

In the text pass one compare stands behind a store instead of in front of it; the rest of the instructions are the original's

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Open

All 1,347 instructions are there. One place differs:

- **0x4612F8**: the compare of `cursorLineMove` stands behind the store to `DAT_00df3348`, in the original in front
  of it.

## 0x460A9E: the cursor's x through a reference

In the first drawLine of the NEWPARAGRAPH arm `dialogContentX + xModify` and `leftPosition` had each other's
register. Local copies of the value never gave the original's order together with its instruction count: operand
orders, a local for the argument, the sum written out in the call, `xModify` added last, const locals with names of
their own, and more symbols in front of the unit. `int const& contentX = this->dialogContentX;` does, and so does a
pointer to the field. The other two cursors compile to the same code either way and keep the plain local. That the
original had a reference there is a guess.

## Tried for 0x4612F8

The compiler moves the read in front of the store only when the store cannot hit `*this`. With `DAT_00df3348` as a
static inside the function the place is right; it is a global of the project, so that was not taken. The field read
into a local first, a flag, the store inside the condition and the store in both arms are all worse.

## The jump out of SOUND

`goto soundDone` decides which copy of the print arms' common end survives, also with the callee visible. With a plain
`break` there the listing has eight instructions fewer than the original's. All 128 combinations of a plain `break`
and `if / else` in the seven print arms from SOUND to TAB were compiled; none is better.

Read-write barrier sweep on the earlier form (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement):
none above 0.9503 (with stack offsets).

## Added by later sweeps on the earlier form of this function

Byte-sized vanishing tests (2026-12-24, `(char)(v) == n` in place of one existing test, scratch folder `byte`): the index / line-height tests byte-sized: worse (1351-1353 instructions) or identical.

### Slots swapped back (2026-12-24, 94.7 -> 95.9, subagent, scratch folder `ag_ph`)

The CENTRE, ENDCENTRE, NEWPARAGRAPH and TAB debug arms end with `goto debugText;` (label in front of the ENDLINK debug
arm's store) instead of their own `textToRender.text = wideTextBuffer; break;`: the late tail merge makes the same
shared store, so the code is unchanged, but textToRender loses four references (22 -> 18) against isPlain's 19 and the
two take the original's slots (0x20 / 0x24). Three gotos tie at 19 and do not swap. Raising isPlain past 22 by arms
always disturbs register colouring (colorGreen spilled). Unit compile `--sbs -s` 0.9503 -> 0.9636, rows 50 -> 32.
Left: index in ebp (original ebx) and the load order in the volatile print arms; the NEWPARAGRAPH debug part uses the
zero register in the original (`mov [isPlain], ebp`, `cmp cx, bp`); small order differences at original rows 86, 157,
1237, 1325.

## Findings on the earlier match/function-order source (before the merge of reimpl/progress-627)

#### Weight through tests in existing arms (2026-12-24)

The stack weight counts references to the memory home after allocation (GreatestLord gained its display rank
slot by one test in existing vanishing arms). Here isPlainTextTokenUnk would need +4 (19 -> 23, textToRender
22). Its home is referenced by stores and by the `cmp [isPlain], 0` tests of the print tail (original lines
712-796). Tests on isPlain added to or replacing the tests of the FONT line-height arms (`== n` or `> n`, two to
four of them) give it no weight at all (colorjoin LIST: 19 each time); replacing both line-height tests costs
currentFontLineHeight 2 (72 rows). Three to five single-statement arms (`textMemIndex += 2`) with isPlain tests:
identical code (merged before the slot layout).

The FONT case sets `isPlainTextTokenUnk = FALSE` just before its line-height arms, so tests on it there are folded
(hence the zero weight). In the print tail, where the flag is read from memory, three or four identical arms
around `lineStartY = lineY; lineEndY = ...` (either of the two places, or both) with `isPlainTextTokenUnk == n`
tests are not merged away: 1348-1360 instructions, 140-323 rows (scratch folder `ph3`).

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

Arm sweep over the whole function (2026-12-24, scratch folder `ph5`): three identical arms with tests on lineY or
currentHotspotIndex around each one-line statement (492 variants that compile): none beats the current form
(0.9503; 130 give identical code).

Arm sweep with isPlainTextTokenUnk tests (2026-12-24, scratch folders `ph7`, `ph8`): 229 places, 174 give identical
code; `colorjoin_probe.py` on those: 172 leave the weight at 19, two (around `hotspotStepCountUnk = -10000` and
`this->cursorLineMove = 0` in the cursor block) give 20. Both together, or more tests at either, change the code
(1348-1359 instructions). +4 is not reachable this way.

Read-write barrier sweep (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement, scratch folder `rwb`): none above 0.9503 (with stack offsets).

Byte-sized vanishing tests (2026-12-24, `(char)(v) == n` in place of one existing test, scratch folder `byte`): the index / line-height tests byte-sized: worse (1351-1353 instructions) or identical.

#### Zero register in the NEWPARAGRAPH debug part (2026-12-24, subagent, scratch folder `ag_ph2`, no gain)

color_probe `--uses --uses-stage 8` per re-split round: one piece of the zero constant covers lines 494-554 until about
round 16; around round 17 c2 cuts it into [494..548] (later ebp, key -42, benefit c40 = 2) and [553-554], the debug part,
which holds only its reload, the isPlain store and the wcscpy index start: benefit 0 (key 2), no register, so its uses
become immediates and `test`. The original keeps 553-554 in the ebp piece or gives it benefit >= 1; split_probe.py never
prints the debug block, so the cut's reason is not seen yet. Index in ebp, not ebx: the index locals may take only
ebx/ebp, and ebx carries 39500 cost from the byte uses of 0 and 1 in the SOUND flag code (register-only).
Ruled out: charColor/isPlain order, an inverted test with break, NEWPARAGRAPH's own textToRender store (identical or
slots worse), the debug part copied into both arms of useAlternateHelpTab (unmerged, delta 15), three vanishing arms around
each NEWPARAGRAPH statement on lineY / tokenStartIndex / currentFontLineHeight / leftPosition (104 variants), and for the
volatile arm load order a buffer local, barrier forms, textMemIndex read directly (all break tail merges). Rows 86/157:
the constant 1 is reloaded into ecx on each edge in the original, in the join block in ours.

#### Zero register kept in the debug part (2026-12-24, 95.9 -> 97.3, subagent, scratch folder `ag_ph3`)

In the 11th InsertAdditionalSplits call (re-split round 17) all NEWPARAGRAPH blocks are in region 4 and the loop head
(target of every break) in region 2 with the pre-loop block; c2 puts a split point at the last tuple of each loop-head
predecessor in another region, and the NEWPARAGRAPH debug test block is one: the split cuts both its exits, so the
debug part becomes a benefit-0 piece (confirmed in cdb, skip_edge.py skipping that one split point). `_ReadWriteBarrier()`
after the debug if, before its break, gives the non-debug exit its own block (the split moves there); a second barrier
before TAB's break makes that exit identical so they merge after allocation (no extra jmp). Unit delta 2 -> 0, kind
0.9978, `--sbs -s` 0.9651. Left: the NEWPARAGRAPH jne lands on the jmp of TAB's exit, not on the loop head (any partner
ends in a jmp); the rest as above. Ruled out: one barrier alone or behind a lineY test (extra jmp, delta 1), three arms
with memory tests (delta 6), `__assume` on the exit (no change), a barrier before the post-switch continue (delta 47).

#### Render loop store, remaining rows (2026-12-24, 97.3 -> 97.4, subagent, scratch folder `ag_ph4`)

Second render loop: `int oldCharPos = charXPos;` before `lineHasGlyphsUnk = TRUE;` puts the `mov [esp+0x70], 1` store
after `mov ebp, ebx` as the original (rows 1237/1239). Left, real: the constant 1 (rows 86/157) - in re-split round 14
the hotspot head block is a region of its own and its only predecessor (the tokenStartIndex test block) holds no
uncoloured candidate, so the split lands at the head block's entry; the original needs it at the last tuple of the test
block (test block in a region with both successors outside, or the shared airlock in the earlier test block's region);
no source form found. The volatile print arms (6 rows): a volatile read gets an ordering edge to every later memory
access in the scheduler, so no later-written load can be issued before it. The NEWPARAGRAPH jne target; row 1325
(end case: cmp before the global store). Register-only: the index in ebp, the lea operands of the NEWPARAGRAPH drawLine.
Ruled out: 461 single barriers (one before each statement), 224 arm / barrier variants around lines 100-145, per-failed-
test arms on the hotspot condition; for 1325 if/else with the store in both arms (stores never merge: eax vs edx); for
the volatile arms inline / commuted subscripts, a volatile buffer local (1341-1345 instructions), a plain read with
FONT-style arms (1348, slots move), folding expressions.

#### Constant 1 via airlocks (2026-12-25, 97.4 -> 97.5, subagent, scratch folder `ag_ph5`)

Split points do not decide rows 86/157 (the ias_probe block lines are file line - 46; moving splits in IAS calls 6-14 left
the code the same or worse). Each edge into the switch join gets a reload block (airlock; GrgAirlockEnterloads
0x10b59320), and an edge reuses the previous airlock when its reload set is the same. In ours the ==6 edge and the index
test edge shared one, a two-predecessor target blocks the head merge, so `mov ecx, 1` could not move up into the index
test block; forcing the `< ' '` and ==6 edges to share one and the index edge its own (cdb airlock.py --force) gives the
original. Source: `if (useAlt) { if (v < ' ' && tok != NP) { if (idx == act) { body; goto hotspotExit; } } else {
hotspotExit: _ReadWriteBarrier(); } }`: the barrier arm gives the two early false edges one block (without the goto an
extra jmp is left, delta 1). Real rows 28 -> 24, kind 0.9985. Ruled out: split moves (phx.py), forced regions (skp.py),
vanishing == 1 / == 6 compares as ternaries or goto arms (one fixes 157 but hoists the load, delta 2), other barrier places.

#### End case store order (2026-12-25, 97.5 -> 97.6, subagent, scratch folder `ag_ph6`)

Row 1325: both arms of `if (0 < cursorLineMove)` begin with the same load and store; merged after allocation, the store
goes between the cmp and the jle. Source: `_ReadWriteBarrier(); DAT_00df3348 = offset;` at the head of both arms (without
the barrier the load is hoisted before the cmp); the then arm uses `int const offset` for the store and the add; in the
else arm offset is read by two vanishing tests (three identical arms), which makes it a candidate in eax so the copies
merge. The second load raises hotspotIndexOffset's slot weight 11 -> 12; one more stack reference each for
tokenStartIndex (three-arm barrier construct before `hoveredTextIndex = tokenStartIndex + i`), currentFontClass (test
around the end case's `helpContentScrollOffsetY = lineStartY`), lineEndY (test around PIC's `helpTextLinkActive = FALSE`)
restores the slot order (13/12/12/12, slot_probe). Slot weight rules: only the first test of a three-arm chain counts;
a read counts only where it reads the slot, not a register; ties sort by an unstable qsort (every 4-way tie at 12 failed).
The `mov [eax], 0xffff` row is a listing difference only. Left: the NEWPARAGRAPH jne target (removing both barriers fixes
it but delta 2; vanishing zero tests in the debug part give the piece benefit 4 but edx and an xor, delta 1; any barrier
partner ends in a jmp and c2 does not thread jumps after allocation), the volatile index arms (6 rows), register-only rows.

#### NEWPARAGRAPH target without barriers (2026-12-25, subagent, scratch folder `ag_ph7`, not taken)

Both barriers removed and `lineHasGlyphsUnk = FALSE;` on render path 1 in three identical arms whose first test reads
textMemIndex: delta 0, 1347, the NEWPARAGRAPH jne lands on the loop head, the debug part keeps `cmp cx, bp`, but 38 real
rows against 22 (a stack slot swap): the arms raise lineHasGlyphsUnk's weight 8 -> 9 above centreActive (8), and the
unstable QSortColors then reshuffles 0x44/0x50/0x5c, 0x60/0x6c, 0x64/0x70. Mechanism: without the barriers the
NEWPARAGRAPH debug jne goes through an airlock shared with the ENDLINK test and the first render loop's zero-trip jle (all
three edges lack textMemIndex and need the same entry load); before IAS round 11 the render edge gets a second airlock in
front of the shared one, which makes the shared airlock join group 2, so the split lands on the debug test block and the
ebp zero piece is lost. A textMemIndex read on render path 1 means that edge needs no airlock, so the split moves to the
airlock's own entry (confirmed in cdb by forcing the render edge onto its own airlock). Next: add the textMemIndex read
without raising lineHasGlyphsUnk's weight. Ruled out: vanishing tests or barrier-only arms on ~20 variables (fold; delta
2-8), two arms, arms around `lineY +=` / the leftPosition load (delta 9-22), around `centeringXOffset = 0` / the font line
height store (delta 2), weight compensation on centreActive / previousHotspotIndex (54-201 rows, ties re-sorted).
