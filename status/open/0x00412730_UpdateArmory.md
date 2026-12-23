# UpdateArmory (0x00412730)

- Score: **97.8%**
- Source: `src/OpenSHC/Map/Buildings/UpdateArmory.cpp`

## Status line

frame and slots match; left: in the bow arm the original holds the constant 1 in ebp (the given flag) and starts the ebx copy of it behind the arm, ours starts it in ebx inside the arm; owner is kept in ebx up to the first test where the original reloads it; two lea in the pile loop are issued one instruction early; vanishing tests found by the sweep (97.8)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateArmory.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateArmory.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateArmory.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

## Branches that land on another instruction

The diff folds labels to `L`, so these do not show in it. See msvc-backend.md, "Where a
callee-saved `pop` lands".

```
target  orig    39 jle      ->    57 cmp dword ptr [esi + G], 0x0       ours    38 ->    58 mov ebx, 0x1                       src 43
target  orig    48 je       ->    57 cmp dword ptr [esi + G], 0x0       ours    47 ->    58 mov ebx, 0x1                       src 43
target  orig    59 jle      ->    78 mov eax, dword ptr [esi + G]       ours    60 ->    79 cmp dword ptr [esi + G], 0x0       src 53
target  orig    68 je       ->    78 mov eax, dword ptr [esi + G]       ours    69 ->    79 cmp dword ptr [esi + G], 0x0       src 53
target  orig   200 je       ->   205 push edi                           ours   200 ->   205 mov ebx, dword ptr [esp+N]         src 118
```

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23; scratch folder `me_armory`)

85.1 -> 87.1 (above the old best-raw 85.6, that file is gone).

- **The sprite's first value has its own slot.** The original stores 1 at entry (`mov [slot], 1`), in the
  highest slot of a frame of 0x20, and loads it in front of the pile loop (`mov edx, [slot]`); the display flag
  beside it is an immediate store. `int sprite = 1;` at the top of the function is not that: the whole sprite
  web is then spilled and the loop keeps it in memory. A separate local set at entry with a memory home (dead
  address-taking) and `int sprite = initialSprite;` at the loop gives the original's store, slot, load and loop
  registers. A volatile local gives the same store and load, but the zero register then starts fifty lines
  earlier and takes ebp for the whole loop.
- Crossbow arm: building store before the countdown, as in the other arms.

Open, with what was measured (`color_probe.py` rounds):

- **Bow arm.** Original: `mov ebp, 1; add [current], ebp; add ebx, -1; add [building], ebp; mov [start], ebx;
  mov [countdown], 100`, and `mov ebx, 1` once behind the arm. That is the flag set first with the constant 1
  living in the flag's register inside the arm, and the ebx piece of the constant starting behind it. Ours
  starts the ebx piece inside the arm after the start count dies, with a second `mov ebx, 1` on the path
  around the arm. `resourceGiven = TRUE;` as the first statement of the arm (scratch `j1.cpp`) gives the arm
  exactly, but the constant then loses ebx in all later arms: without the bow arm's references its web is cut
  into one three-reference piece per arm, the start counts (key 22 each) are served first and stay in ebx
  across the calls (`push 1`, `test ebx, ebx` six times). Needed: the bow arm as in `j1.cpp` and the constant
  as one piece over arms two to seven (key 95 in the current form).
- Owner: `movsx ebx` at entry and `mov esi, ebx` at line 45 where the original loads into edx, stores, and
  reloads `mov esi, [slot]`.
- Two `lea edx, [eax + K]` in the pile loop are issued one instruction early; the count temporaries of the eight
  comparisons are right.

Added 2026-12-23 (automatic sweep): tests on `owner` around `resourceGiven = TRUE;` raise the raw unit ratio
(0.8635 -> 0.9335) but lower the kinds (0.9717 -> 0.8916, delta 5 -> 6). Not taken.
