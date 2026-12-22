# processHelpRichTextTokens (0x0045FDC0)

- Score: **86.7%**
- Source: `src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp`

## Status line

Reimplemented; the debug view arms keep the token index in a local over the print (volatile read, match-driven) and are written as if / else, which moves the merged print tail and the text code after the switch next to the SOUND arm (the original has them after the ENDLINK arm, one case later). Left: that placement, the four PIC position arms' own add and store of the index (ours merges them into the shared tail), tokenStartIndex kept in ebx across the arms (the original reuses ebx for the index), load order of the buffer pointer and the index; 12 bytes short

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
