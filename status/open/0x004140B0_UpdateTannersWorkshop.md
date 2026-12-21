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

## Findings

(none written yet)
