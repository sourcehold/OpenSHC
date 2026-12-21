# playAiLordMessage (0x004B7C90)

- Score: **86.7%**
- Source: `src/OpenSHC/Rendering/Bink/AIMessageQueue/playAiLordMessage.cpp`

## Status line

The message's text width is saved, the variable reused for the sender's name and restored, as the original's one spill slot shows; the text pointer of the first measuring call sits in a local, which lets both arms share the call's argument pushes like the original (81.7 -> 86.7); remaining: in the third call of each arm the original loads x into ecx and the text into edx before the pushes where ours loads them late into eax/edx (RegAssign rotation); locals for the text, the x or the y argument of that call compile identically

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Rendering/Bink/AIMessageQueue/playAiLordMessage.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Rendering/Bink/AIMessageQueue/playAiLordMessage.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Rendering/Bink/AIMessageQueue/playAiLordMessage.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
