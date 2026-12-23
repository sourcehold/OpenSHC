# discoverMapFiles (0x00477EE0)

- Score: **95.9%**
- Source: `src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp`

## Status line

Reimplemented; left: at the second FindFirstFileA the original compares with an immediate -1 and stores the exception state -1 as an immediate behind the branch, ours shares -1 in ecx and stores the state in front of the branch (one or, one jmp of loop padding); Return value optimization, always needs SHC_3BB0A8C1_0x00477B00 active

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## After the reccmp fix (2026-12-23, 95.9, source unchanged; scratch folder `dmf`)

sourcehold/reccmp#6 is merged and both venvs are upgraded (c4ab5ff2); the handler address no longer counts.
Left, at the second FindFirstFileA (line 135): the original has `cmp eax, -1`, the branch, and behind it
`mov [state], 0xffffffff` in each copy of the path string's destructor; ours loads -1 into ecx
(`or ecx, -1`), compares with it and stores the exception state from it in front of the branch. No change
with `(int)_handle == -1`, `(uint)_handle == 0xffffffff`, `!=` with `continue`, or the assignment inside
the condition; `(int)_handle + 1 == 0` changes the compare.
