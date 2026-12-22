# LaunchSkirmishGame (0x00441270)

- Score: **63.0%**
- Source: `src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp`

## Status line

Frame equal (map file name buffer of 1008 bytes at the original's offset); the menu view switch as two calls (the original pushes the delay in each arm), the tech level test as <= 2, the AIV keep fallback after the AIV arm, the first loop's counter declared at the top and the saves in the original's order. Left: the original keeps the constant 1 in ebx until the AI keep loop and spills the trail type to a stack slot; ours gives ebx to the trail type at the first save (re-reading the global for either test pair or dropping the early counter does not move it), and the loop pointers and constants downstream follow

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22, looked at, not changed)

`unitqd.py SRC -s --sbs`, `color_probe.py WRAPPER --name LaunchSkirmishGame --uses --postspill`:

- The original holds the constant 1 in ebx from the start of the function to the keep placement loop (about
  original instruction 640): `add esi, ebx` eight times, `cmp eax, ebx`, eight `mov [..], ebx` in the restore
  block, `add [esp+N], ebx` for the two counters of the first player loop. Ours has the 1 in ebx only until
  `trailType` is read; then `trailType` (key 298) takes ebx in the first colouring round and the 1 (key 222) gets
  pieces (`mov eax, 0x1`, `mov esi, 0x1`, immediates).
- In the original `trailType` is on the stack (`mov eax, [esp+0x14]` after the calls, `cmp eax, 0x2`).
- A memory home for `trailType` (address taken in dead code) is not the answer: 1136 instructions against 1121,
  kind 0.9728 -> 0.9411 (the saves and restores around it change).
- In the first player loop the original has three induction pointers like ours, but keeps the one into
  `currentAIArray` on the stack (`[esp+0x18]`) and the 1 in ebx; ours has all three in registers and writes 1 as
  an immediate. This follows from the same ranking.
- The save / restore blocks of the skirmish settings differ in the order of loads and stores only.

Next: find what gives the 1 seventy-six more key units or `trailType` fewer (each reference of `trailType` in the
big save block counts twice the number of candidates referenced there). Candidates: fewer named locals in that
block (the original may copy a struct instead of saving fields one by one), or `trailType` re-read from
`DAT_GameCore` after the calls instead of kept.
