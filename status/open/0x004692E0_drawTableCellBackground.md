# drawTableCellBackground (0x004692E0)

- Score: **95.2%**
- Source: `src/OpenSHC/UI/Drawing/PencilRenderCore/drawTableCellBackground.cpp`

## Status line

One instruction: the original reads the stripe index as a sign-extended byte (movsx edi, byte ptr [esp + 0x10]); a char parameter, a char cast, char/short locals and a char stripe picture all load the byte above the pushes instead (movzx or mov al), so int stays

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/Drawing/PencilRenderCore/drawTableCellBackground.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/Drawing/PencilRenderCore/drawTableCellBackground.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/Drawing/PencilRenderCore/drawTableCellBackground.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
