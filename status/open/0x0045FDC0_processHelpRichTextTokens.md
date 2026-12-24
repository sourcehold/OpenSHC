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
