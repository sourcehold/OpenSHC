# takeScreenshot (0x00479540)

- Score: **99.7%**
- Source: `src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp`

## Status line

Reimplemented, every instruction as in the original; only the address of the unnamed exception handler differs (it starts with the security cookie check, which reccmp does not recognise as a handler)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/Drawing/WindowAndDirectDraw/takeScreenshot.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Exception handler address (2026-12-23)

The only difference left is `push <handler>`: the handler of a function with a guarded buffer starts with
the security cookie check (`mov edx, [esp+8]; lea eax, ...; xor ecx, eax; call __security_check_cookie`)
in front of `mov eax, <funcinfo>; jmp ___CxxFrameHandler`. reccmp's `find_eh_handlers` only recognises a
handler that starts with the `mov eax`, so neither side gets the `__ehhandler` name and the two raw
addresses are compared. A source change cannot fix this; it needs reccmp (sourcehold/reccmp,
`analysis/funcinfo.py`) to accept the cookie prologue.
