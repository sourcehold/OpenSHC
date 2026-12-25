# processHelpRichTextTokens (0x0045FDC0)

- Score: **97.6%**
- Source: `src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp`

## Status line

the end case stores the hotspot offset at the head of both arms behind barriers (merged after allocation, the store between the cmp and the jle as the original), with vanishing tests keeping the stack weights in the original order; the two early false edges of the hotspot test share one block (a barrier arm reached by goto), so the edges into the switch join get the original's reload blocks and the constant 1 is loaded in the index test block; barriers before the NEWPARAGRAPH and TAB breaks give the non-debug exit a block of its own, so c2's split of the zero constant moves off the debug part, which keeps the zero register as the original (structure as the original in the unit compile; the NEWPARAGRAPH jne now lands on the jmp of the merged exit); the CENTRE / ENDCENTRE / NEWPARAGRAPH / TAB debug arms jump to one shared textToRender store (merged late anyway), which lowers its stack weight so the two flags take the original's slots; The print tail is in the STRING arm and the text code behind the ENDLINK arm, as in the original (SOUND leaves through a break of its own placed behind STRING); the four PIC arms have their own index step; LINK reads the index once in front of its two arms; the picture position token is read at index + 1 before the index is stepped; the line height has its slot through two vanishing tests; kind 0.9967, delta 3. Left: the slots of isPlainTextTokenUnk and tokenStartIndex exchanged, the index in ebp (original ebx) with a register copy in FONT, the zero register in the NEWPARAGRAPH debug part; vanishing tests found by the sweep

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

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    87 jne      ->   157 mov edx, dword ptr [esp+N]         ours    86 ->   156 mov edx, dword ptr [esp+N]         src 111
target  orig   182 ja       ->   725 add ebx, 0x2                       ours   182 ->   196 add ebp, 0x2                       src 153
target  orig   446 jmp      ->   721 mov dword ptr [esp+N], 0xff        ours   446 ->   475 mov dword ptr [esp+N], 0xff        src 292
target  orig   464 jne      ->   475 cmp edx, ecx                       ours   465 ->   591 cmp edx, ecx                       src 306
target  orig   713 jne      ->   546 add dword ptr [esp+N], 0x2         ours   720 ->   661 add dword ptr [esp+N], 0x2         src 423
target  orig   727 jmp      ->   596 lea ebp, [esp+N]                   ours   728 ->   475 mov dword ptr [esp+N], 0xff        src 430
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22: 81.6 -> 86.7; kind 0.9032 -> 0.9654, delta 5 -> 9; 1342 instructions against 1347, 12 bytes short)

Read first: `tools/compiler-internals/msvc-backend.md`, "Which copy of a common tail survives". The instruction
content of this function is almost the original's; what differs is where the late tail merges leave the shared
code of the thirteen debug view arms, and with it where the text code after the switch is laid out.

Done:

- Index local in the seven print arms (`int const index = *(int volatile*)&textMemIndex;` ... `textMemIndex =
  index + 2;`). The original holds the index in ebx across `PrintToDestination`. A plain read is loaded into eax
  and copied (`mov ebp, eax`), one instruction more per arm.
- COLOUR, LINKCOLOUR, LINK and INCLUDE as `if (debug) {...} else {...} break;`. With a `break` inside the debug
  arm the shared tail stayed in COLOUR and the text code followed it; now both are at SOUND.
- `quick_diff.py` showed the original 74 instructions short (the end case, reached only through the jump table);
  fixed in the tool. Scores of this function from before that fix are not comparable.

Tools: `python tools/compiler-internals/tailmerge_probe.py <unit wrapper> --name processHelpRichTextTokens
--first-line 44` (the wrapper is the `u_processHelpRichTextTokens_*.cpp` that the unit quick_diff leaves in
`build-RelWithDebInfo/batch/unitqd/`).

## Still open

1. **Tail and text code one case too early.** Original: print tail in STRING (0x46096e), `lea ebp; mov [text],
   ebp` at the end of the ENDLINK debug arm (0x460777) with the text code behind it (0x460782). Ours: both in
   SOUND. Making the debug part of SOUND the then-arm (the original's layout: `jne` to the non-debug part) should
   give the original's order by the rules, and gives kind 0.8709 instead: the FONT tail is declined against the
   STRING tail because the scheduler places `mov [charColor], 255; mov [isPlain], 0` between `lea` and `push` in
   STRING and after the `push` in the other arms (original: after the `push` in all). Source order of the two
   stores and of the index declaration does not change the scheduling. Next: find what orders those stores
   (`sched_probe.py` on the STRING arm), or make the argument evaluation of STRING identical to the others.
2. **PIC position arms.** Original: each of the four arms has `add ebx, 2` between the wcscat moves and its own
   `mov [index], ebx`, then `jmp` to the shared two instructions. Ours merges add and store into the shared tail
   (28 bytes). `index += 2;` before the wcscat changes nothing; the common statements written once after the
   inner switch give delta 8 but kind 0.887.
3. tokenStartIndex stays in ebx through the arms in ours, so the index is in ebp; the original reuses ebx for
   the index and reloads tokenStartIndex from its slot (`mov ebx, [esp+0x38]` at 0x460823).
4. `mov ecx, [esi]` (buffer pointer) before `mov ebx, [index]` in the original, the other way round in ours.

## Agent pass (2026-12-22: 86.7 -> 89.7; kind 0.9654 -> 0.9952, delta 9 -> 5; 1350 instructions against 1347, 32 bytes long)

Open items 1 and 2 above are solved by one form: the SOUND arm's debug part is the then-arm and ends with
`goto soundDone;`, and `soundDone: break;` stands at the end of the STRING case, behind its two `break`s. The
print tail is then in STRING, `lea ebp; mov [text], ebp` and the text code follow the ENDLINK debug arm, and each
PIC position arm has its own `add reg, 2` and `mov [index], reg`. The FONT debug arm reads the index plainly
(one `mov ecx, [esi]` in front of the `jne`, as in the original, for one register copy).

Mechanism (cdb probe on `FgDoCommonTailMerge`, scratch `ag_help/mprobe.py`):

- The "scheduler orders the flag stores" lead was wrong: the stores sit behind the `push` at `preencode` and are
  moved in `dop2_FinalFlowOpts` (the pairwise merge relinks matched tail nodes).
- The six-instruction print tail is exactly 20 bytes, and a merge needs more than 20 unless the kept jump has a
  credit. Only SOUND matches STRING over eight instructions (both push the buffer through ecx), so SOUND has to
  be tried against STRING before FONT .. INCLUDE: a jump declined against the current keeper is not retried
  after the keeper gains its credit.
- Order of a label's reference list: `break`s in source order; a `goto` to a `label: break;` with no other
  predecessor takes that `break`'s position; retargeted jumps (then-arm ends, inner-switch breaks) last;
  references to a user label right behind the switch first.
- `FgCodeMotion` (0x10b312c0), first loop, moves the code after the switch behind the first unconditional jump in
  layout order whose target has no fall-through predecessor. Its second loop looks like tail duplication (a
  block of at most 20 bytes copied in place of a jump to it), which would be where the per-arm PIC code comes
  from; read from the decompilation, not probed.

Tried, worse (ratio): SOUND debug as a plain then-arm 0.8709; `goto` from SOUND to a label after the switch
0.9580; `soundDone: break;` at the end of the PIC or of the SOUND case 0.9573; a label in STRING with only SOUND
jumping to it 0.8955; all print arms `goto` a label in STRING 0.8985 (the merges are the original's, the text
code lands behind PIC LEFT); plain index reads in all arms 0.9922 with four instructions more; a `buffer` local
in front of the volatile read 0.8946.

## Still open (after this pass)

1. The index is in ebp (original ebx), and `mov reg, [index]` comes before `mov reg, [esi]` in the volatile
   arms. In LINK the original loads both in front of the `jne`; ours loads them twice (two instructions, 6
   bytes, and one `jne` goes long). `index` declared in front of LINK's `if` and used in both arms gives the two
   loads but turns the else part's `add [index], 2` into `add reg; mov` (scratch `ag_help/vlLA.cpp`).
2. A plain read gives a direct load into the callee-saved register only when the index is used as an address
   again after the call (the PIC arm); no neutral way found for the other arms.
3. NEWPARAGRAPH debug part: the original uses its zero register (`mov [isPlain], ebp`, `cmp cx, bp`), ours
   immediates (4 bytes).
4. The older order hunks at original lines 84, 154, 281, 1227 and 1314.

Tool defect found: `quick_diff.py -d` writes `Lf` / `Lb` only on the original's side, so a `-d` diff marks every
branch. Not fixed yet.

## 89.7 -> 93.0 (2026-12-23; scratch folder `help`)

- LINK: the original loads the text buffer and the index in front of the branch on the dialog mode (a head
  merge of the two arms). One volatile read of the index in front of the `if`, used by both arms, gives
  that (delta 5 -> 3). The plain read hoisted there does not; the read left in the first arm takes ebp
  there and ebx in the other arm.
- Picture position token: read at `textMemIndex + 1` before `++textMemIndex` (`[buffer + index*2 + 2]`).
- Slots: the original has currentFontLineHeight at 0x1c, isPlainTextTokenUnk at 0x20, tokenStartIndex at
  0x24; ours had tokenStartIndex first. Three vanishing arms on the line height around its FONT assignment
  raise its weight into the first slot (22 rows fewer).

Still open:

- isPlainTextTokenUnk (0x20) and tokenStartIndex (0x24) are exchanged. Declaration order changes nothing.
  Vanishing arms on either variable at 20 statements: no change where the flag's value is known (folded),
  worse behind the switch.
- FONT: the index is read into eax and copied to ebp where the original reads it into ebx. A volatile
  read, a named size local, or no local (`textMemIndex += 2`, kind 0.887) do not help.
- the zero register in the NEWPARAGRAPH debug part (one `test` against one `cmp`).

## The exchanged slot pair is textToRender, not tokenStartIndex (2026-12-24)

`colorjoin_probe.py <unit_007.cpp> --name processHelpRichTextTokens`: one pass (frame > 0x80), every element a
colour of its own, sorted by `StkColorCmp` (weight * 1000 / size, descending) and laid out upwards from esp+0x10.
Weights: textMemIndex 55, leftPosition 27, hotspotStepCountUnk 26, currentFontLineHeight 24, textToRender 22,
isPlainTextTokenUnk 19, charColor 17, ... tokenStartIndex 12. The rows at 0x20 / 0x24 are the store of
textToRender (`mov [esp+0x20], ebp` behind getWideCharOrWideCharPointer; original 0x24) and isPlainTextTokenUnk
(original 0x20). So the original has isPlain heavier than textToRender (or textToRender lighter): +4 for isPlain.

Tried: three vanishing arms on isPlainTextTokenUnk around each of the seven small stores behind the switch
(`hotspotHandled = TRUE`, `lineHasGlyphsUnk = TRUE/FALSE`, `hotspotStepCountUnk = 0`) and every pair of them:
all worse (60-196 rows against 50).

Also tried (2026-12-24): each of the 14 `isPlainTextTokenUnk = ...` stores alone in three identical arms on
`this->helpDialogVariant` (no stack weight for the test): identical code each time (single-store arms merge
before the stack layout). textToRender written once instead of in the five PIC position arms (after the inner
switch: kind 0.904; in front of it or of the print: kind 0.950, 1364 instructions): the tail merges break.
The `[esp + eax + 0x14c]` against `0x80` rows of the buffer are a symbolic-offset artefact of `-s`, not a diff.

### Weight through tests in existing arms (2026-12-24)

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

### Slots swapped back (2026-12-24, 94.7 -> 95.9, subagent, scratch folder `ag_ph`)

The CENTRE, ENDCENTRE, NEWPARAGRAPH and TAB debug arms end with `goto debugText;` (label in front of the ENDLINK debug
arm's store) instead of their own `textToRender.text = wideTextBuffer; break;`: the late tail merge makes the same
shared store, so the code is unchanged, but textToRender loses four references (22 -> 18) against isPlain's 19 and the
two take the original's slots (0x20 / 0x24). Three gotos tie at 19 and do not swap. Raising isPlain past 22 by arms
always disturbs register colouring (colorGreen spilled). Unit compile `--sbs -s` 0.9503 -> 0.9636, rows 50 -> 32.
Left: index in ebp (original ebx) and the load order in the volatile print arms; the NEWPARAGRAPH debug part uses the
zero register in the original (`mov [isPlain], ebp`, `cmp cx, bp`); small order differences at original rows 86, 157,
1237, 1325.

### Zero register in the NEWPARAGRAPH debug part (2026-12-24, subagent, scratch folder `ag_ph2`, no gain)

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

### Zero register kept in the debug part (2026-12-24, 95.9 -> 97.3, subagent, scratch folder `ag_ph3`)

In the 11th InsertAdditionalSplits call (re-split round 17) all NEWPARAGRAPH blocks are in region 4 and the loop head
(target of every break) in region 2 with the pre-loop block; c2 puts a split point at the last tuple of each loop-head
predecessor in another region, and the NEWPARAGRAPH debug test block is one: the split cuts both its exits, so the
debug part becomes a benefit-0 piece (confirmed in cdb, skip_edge.py skipping that one split point). `_ReadWriteBarrier()`
after the debug if, before its break, gives the non-debug exit its own block (the split moves there); a second barrier
before TAB's break makes that exit identical so they merge after allocation (no extra jmp). Unit delta 2 -> 0, kind
0.9978, `--sbs -s` 0.9651. Left: the NEWPARAGRAPH jne lands on the jmp of TAB's exit, not on the loop head (any partner
ends in a jmp); the rest as above. Ruled out: one barrier alone or behind a lineY test (extra jmp, delta 1), three arms
with memory tests (delta 6), `__assume` on the exit (no change), a barrier before the post-switch continue (delta 47).

### Render loop store, remaining rows (2026-12-24, 97.3 -> 97.4, subagent, scratch folder `ag_ph4`)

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

### Constant 1 via airlocks (2026-12-25, 97.4 -> 97.5, subagent, scratch folder `ag_ph5`)

Split points do not decide rows 86/157 (the ias_probe block lines are file line - 46; moving splits in IAS calls 6-14 left
the code the same or worse). Each edge into the switch join gets a reload block (airlock; GrgAirlockEnterloads
0x10b59320), and an edge reuses the previous airlock when its reload set is the same. In ours the ==6 edge and the index
test edge shared one, a two-predecessor target blocks the head merge, so `mov ecx, 1` could not move up into the index
test block; forcing the `< ' '` and ==6 edges to share one and the index edge its own (cdb airlock.py --force) gives the
original. Source: `if (useAlt) { if (v < ' ' && tok != NP) { if (idx == act) { body; goto hotspotExit; } } else {
hotspotExit: _ReadWriteBarrier(); } }`: the barrier arm gives the two early false edges one block (without the goto an
extra jmp is left, delta 1). Real rows 28 -> 24, kind 0.9985. Ruled out: split moves (phx.py), forced regions (skp.py),
vanishing == 1 / == 6 compares as ternaries or goto arms (one fixes 157 but hoists the load, delta 2), other barrier places.

### End case store order (2026-12-25, 97.5 -> 97.6, subagent, scratch folder `ag_ph6`)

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

### NEWPARAGRAPH target without barriers (2026-12-25, subagent, scratch folder `ag_ph7`, not taken)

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
