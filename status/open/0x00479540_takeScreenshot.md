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

The only difference left is `push <handler>`. reccmp names no handler in either image: `find_funcinfo`
(sourcehold/reccmp, `analysis/funcinfo.py`) looks for the VC6 FuncInfo magic 0x19930520 only (ours is
0x19930522), and the handler of a function with a guarded buffer starts with the security cookie check
in front of the `mov eax, <funcinfo>; jmp ___CxxFrameHandler` that `find_eh_handlers` looks for. A source
change cannot fix this.

Fix prepared, not pushed: branch `fix/eh-handler-cookie-check` (fe0522a7) in the local checkout
`C:\Users\FGOOTJE\reccmp`. Scored with it (`PYTHONPATH` set to the checkout): takeScreenshot 99.7 -> 100,
loadOrSaveGame 99.5 -> 100, discoverMapFiles 95.6 -> 95.9, paths_getSavesPath and
paths_getDocumentsMapsFolderString 98.8 -> 100, nothing lower. The status lines keep the pinned reccmp's
figures until the venv is upgraded.
