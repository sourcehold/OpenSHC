# queueNextBattleMusicSegment (0x0047BF20)

- Score: **97.5%**
- Source: `src/OpenSHC/Audio/mss/SoundSystem/queueNextBattleMusicSegment.cpp`
- Best raw score kept in `status/best-raw/0x0047BF20_queueNextBattleMusicSegment.cpp` (see its header and README.md there)

## Status line

Reimplemented (counted: 89.8 since both early returns are one `state != 5 || not in a game view` test, which is why the block checks the state again and why the original lays it out after the last return; structurally closer: kind 0.9777 -> 0.9847, delta 2 -> 1, every block in the original's place; the 97.5% source is kept in status/best-raw); left, and what shifts the jump displacements: case 5 loads track 25 into eax and track 27 into ecx in the original (ours the reverse, so the later open(25) of the battle branch cannot share it: one mov more), and of the two identical open + battle-level tails of cases 1 and 2 the original keeps case 2's copy, ours case 1's; case order, one loop-count copy after case 5's arms and gotos from cases 1 and 2 to it change nothing

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Audio/mss/SoundSystem/queueNextBattleMusicSegment.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Audio/mss/SoundSystem/queueNextBattleMusicSegment.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Audio/mss/SoundSystem/queueNextBattleMusicSegment.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    72 jmp      ->    43 mov eax, dword ptr [ebp + 0x34]    ours    68 ->    77 call F                             src 64
target  orig    78 jmp      ->    41 mov ecx, ebp                       ours    73 ->    40 push ecx                           src 40
target  orig    82 jmp      ->    68 call F                             ours    81 ->    43 mov eax, dword ptr [ebp + 0x34]    src 49
target  orig   120 jmp      ->    39 mov eax, dword ptr [G]             ours   121 ->    41 mov ecx, ebp                       src 115
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
