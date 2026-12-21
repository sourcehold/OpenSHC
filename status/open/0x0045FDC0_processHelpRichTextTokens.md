# processHelpRichTextTokens (0x0045FDC0)

- Score: **81.6%**
- Source: `src/OpenSHC/Text/TextEditorState/processHelpRichTextTokens.cpp`

## Status line

Reimplemented; the PIC debug view keeps the token index in a local and writes it back with +2 in every position arm (the original keeps it in a register there, with its own add and store per arm instead of one merged tail); remaining: heavy structural mismatch elsewhere, seems functional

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

## Findings

(none written yet)
