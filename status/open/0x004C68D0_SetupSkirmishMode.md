# SetupSkirmishMode (0x004C68D0)

- Score: **83.2%**
- Source: `src/OpenSHC/Game/Skirmish/SetupSkirmishMode.cpp`
- Best raw score kept in `status/best-raw/0x004C68D0_SetupSkirmishMode.cpp` (see its header and README.md there)

## Status line

Register allocation differs (counted: 73.1 since the skirmish mission is assigned before the trail-type tests, structurally closer: kind 0.967 -> 0.997, delta 8 -> 1; the 83.2 source is kept in status/best-raw); left: the mission pointer and the constant 1 swap esi and edi, and the start date is loaded into eax where the original loads ecx, moves it and divides by 12 in esi

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Game/Skirmish/SetupSkirmishMode.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Game/Skirmish/SetupSkirmishMode.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Game/Skirmish/SetupSkirmishMode.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig   127 jmp      ->   143 mov eax, ecx                       ours   127 ->   143 cdq                                src 88
target  orig   136 jmp      ->   143 mov eax, ecx                       ours   136 ->   143 cdq                                src 94
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_skm`)

Registers only: the mission pointer and the constant 1 swap esi and edi. Round one in ours: the loop's `i + 1`
(key 60) takes esi, the mission pointer (45) edi, the list pointer (44) ebp; the constant 1 gets esi in round
three. The original has the mission pointer in esi and `i + 1` in edi, so it serves the mission pointer first.
The three-arm lever goes the wrong way here: the mission pointer lives through the function and pays for the
extra blocks (around the players read it drops to ebp; around the fairness or start-level stores the arms do
not merge because each has a scratch temporary; tests on the pointer itself change the code).
