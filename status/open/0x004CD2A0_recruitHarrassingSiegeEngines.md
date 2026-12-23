# recruitHarrassingSiegeEngines (0x004CD2A0)

- Score: **85.0%**
- Source: `src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp`
- Best raw score kept in `status/best-raw/0x004CD2A0_recruitHarrassingSiegeEngines.cpp` (see its header and README.md there)

## Status line

(counted: 82.9 since the tribe UID is read once, by the test or after the new tribe is made, and stored in front of addUnitToTribe, structurally closer: kind 0.9786 -> 0.9939, delta 1 -> 0; the 85.0% source is kept in status/best-raw); left: the tribe ID and the unit ID swap edi and ebx (the unit ID is served first, key 50 against 44), and the UID sits in eax where the original has edx

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AICState/recruitHarrassingSiegeEngines.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    69 je       ->    75 mov ecx, edi                       ours    69 ->    75 push edi                           src 99
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23; scratch folder `me_harass`)

Structure fixed (164 of 164 instructions, delta 0): the original reads `tribes[tribeID].uid` once per path, in the
test or right after `createTribeForPlayer`, each time through a copy of the tribe ID (`mov ecx, edi; imul ecx`),
and stores it in front of the `addUnitToTribe` call. Ours read it again behind the call and multiplied the dead
tribe ID in place. Now a `tribeUID` local assigned inside the test and in the arm.

Left, registers only:

- tribe ID edi / unit ID ebx in the original, the reverse in ours. Round one serves the unit ID (key 50) before
  the tribe ID (44). Three identical arms around the `aiTribeIDs` store lower both (46 / 42); five arms flip
  them but leave the dead load of the first test in the code; two tests on the tribe ID in front of the
  `hasEngineers` initialisation stay in the code.
- the UID: edx in the original, eax in ours. In the original the two copies and the UID follow the rotation
  (ecx, edx, eax for the player ID, ecx, edx), which is what plain temporaries would give if the store were
  written in both paths and merged late; with the store written once after the `if` and the UID read from the
  tribe (`b1.cpp`) the rotation is one step off and the two stores come in the other order.
