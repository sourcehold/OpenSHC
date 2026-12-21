# RenderMissionObjectives (0x004D76A0)

- Score: **95.5%**
- Source: `src/OpenSHC/UI/MenuViews/ScenarioDescription/RenderMissionObjectives.cpp`

## Status line

The invasion timer's event loop: the original keeps the event count in edi, the event index in ebx and i in edx; ours keeps the count in ebx, i in edi and the event index in eax (loop bound local, reused counter, a guard, the type in a local: no change). Three lea with base and index swapped ([eax + ebx + 6] for column + width + 6; operand order does not move them)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/ScenarioDescription/RenderMissionObjectives.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/ScenarioDescription/RenderMissionObjectives.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuViews/ScenarioDescription/RenderMissionObjectives.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   537 jle      ->   663 cmp dword ptr [G], 0x2             ours   538 ->   567 test eax, eax                      src 357
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
