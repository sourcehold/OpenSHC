# processHelpRichTextTokens (0x0045FDC0)

- Score: **95.7%**
- Source: `src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp`

## Status line

In the print arms except PIC the token index is kept in ebp where the original has ebx and is loaded in front of the buffer pointer, and the NEWPARAGRAPH debug part stores immediates where the original uses its zero register; the original's getWideCharOrWideCharPointer call has a known body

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

1. **The token index in the print arms.** The original holds it in ebx and loads it behind the text buffer's address,
   ours holds it in ebp and loads it in front (in PIC, FONT and STRING through eax). This comes from the call of
   getWideCharOrWideCharPointer, which gets the address of `textMemIndex`: with that function's body visible the
   index locals and the volatile reads are not needed and all these rows are right.
2. **NEWPARAGRAPH, debug part.** Ours stores the flags behind the wcscpy, the original in front of it with its zero
   register. Written in front, the function reads 65.0 here. This is right too with the body visible.
3. **0x460A9E and 0x4612F8.** Two small places that do not depend on that call: the registers of
   `dialogContentX + xModify` and `leftPosition` are exchanged in the first line of the second cursor, and the
   compare of `cursorLineMove` stands behind the store to `DAT_00df3348` instead of in front of it.

## Tried for 0x460A9E

Five operand orders give the same code. A local for the argument, the sum written out in the call, `xModify` added
last and const locals with names of their own are all worse. Seventeen more spellings give nothing. The original
colours the two loads of `leftPosition` in that block separately, ours as one.

## Tried for 0x4612F8

The compiler moves the read in front of the store only when the store cannot hit `*this`. With `DAT_00df3348` as a
static inside the function the place is right; it is a global of the project, so that was not taken. The field read
into a local first, a flag, the store inside the condition and the store in both arms are all worse.

## The jump out of SOUND

`goto soundDone` decides which copy of the print arms' common end survives. With a plain
`break` there the listing has eight instructions fewer than the original's. All 128 combinations of a plain `break`
and `if / else` in the seven print arms from SOUND to TAB were compiled with the callee visible; none is better.
