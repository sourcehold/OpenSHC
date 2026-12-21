# computeMissionCompletionScore (0x004BDE40)

- Score: **88.7%**
- Source: `src/OpenSHC/Map/MapPropertiesState/computeMissionCompletionScore.cpp`

## Status line

goods-score switches: the *5 arm shares the default's store in the original, ours shares the *50 one (temp registers alternate); no case order changes it

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/computeMissionCompletionScore.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/computeMissionCompletionScore.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/MapPropertiesState/computeMissionCompletionScore.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    79 jmp      ->    93 mov dword ptr [esi + eax*4 + 0x145 ours    80 ->    94 mov eax, dword ptr [esi + 0x14560] src 78
target  orig    83 jmp      ->    94 mov eax, dword ptr [esi + 0x14560] ours    83 ->    93 mov dword ptr [esi + eax*4 + 0x145 src 89
target  orig   125 jmp      ->   139 mov dword ptr [esi + eax*4 + 0x145 ours   126 ->   140 mov eax, dword ptr [esi + 0x14560] src 119
target  orig   129 jmp      ->   140 mov eax, dword ptr [esi + 0x14560] ours   129 ->   139 mov dword ptr [esi + eax*4 + 0x145 src 130
target  orig   171 jmp      ->   185 mov dword ptr [esi + eax*4 + 0x145 ours   172 ->   186 mov eax, dword ptr [esi + 0x14560] src 160
target  orig   175 jmp      ->   186 mov eax, dword ptr [esi + 0x14560] ours   175 ->   185 mov dword ptr [esi + eax*4 + 0x145 src 171
target  orig   217 jmp      ->   231 mov dword ptr [esi + eax*4 + 0x145 ours   218 ->   232 mov eax, dword ptr [esi + 0x14560] src 201
target  orig   221 jmp      ->   232 mov eax, dword ptr [esi + 0x14560] ours   221 ->   231 mov dword ptr [esi + eax*4 + 0x145 src 212
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
