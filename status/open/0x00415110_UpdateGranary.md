# UpdateGranary (0x00415110)

- Score: **60.9%**
- Source: `src/OpenSHC/Map/Buildings/UpdateGranary.cpp`
- Best raw score kept in `status/best-raw/0x00415110_UpdateGranary.cpp` (see its header and README.md there)

## Status line

Register allocation differs (counted: 59.6 since the bread/cheese and countdown stores moved, structurally closer: kind 0.700 -> 0.864, delta 35 -> 23; the 60.9 source is kept in status/best-raw); the same at all 64 TU symbol counts (real_shift_sweep), so not the binning. The 62 missing bytes are in the four start-food blocks: the original gives ebx to the cached start amount for bread and cheese only and from the middle of the cheese block on to the constant 1 (one piece over cheese, meat and apples, benefit 3 or more), so meat and apples re-read the amount and owner stays in its stack slot; ours gives ebx to owner and all four amounts and loads the 1 per block (four pieces, benefit 1). A named variable for the 1, resourceGiven set first or used as the 1, volatile reads and pressure_search.py --auto with owner=mem,#1=ebx (222 rewrites) do not change it

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateGranary.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateGranary.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Buildings/UpdateGranary.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-21)

Size: 1438 bytes against the original's 1500 (`unit_001.cpp`), so every function behind it is shifted. It is the
first address step of phase 4.

The 62 bytes are in the four start-food blocks (source lines 43-80, original 0x4151a8-0x4152d0):

| block | original | ours |
|---|---|---|
| bread (0x28c) | start amount cached in ebx across the call; `mov edi, 1` is both the 1 and resourceGiven | same |
| cheese (0x290) | cached in ebx; after the start store `mov ebx, 1`, the adds use ebx, `mov edi, ebx`; the skip path has its own `mov ebx, 1` | cached in ebx, `mov edi, 1` |
| meat (0x294) | `mov eax, [start]; test`, call, then the amount is read again; adds use ebx; `mov edi, ebx` | cached in ebx, `mov edi, 1` |
| apples (0x298) | `cmp [start], 0`, call, amount read again; adds use ebx | cached in ebx, `mov ecx, 1` |

So in the original ebx holds the constant 1 as one piece from the middle of the cheese block to the end of the
apple block. That leaves no callee-saved register for the meat and apple amounts (re-read from memory) or for
`owner`, which stays in its stack slot (`mov esi, [esp+0x1c]`) until it is loaded into edi after the region.

`color_probe.py build-RelWithDebInfo/function-visibility-units/unit_001.cpp --name UpdateGranary --uses --postspill`
shows ours: ebx is given to candidate 29 (bread amount, key 31) in the first round and then, in later rounds, to
`owner` (key -24) and the three other amounts (keys 23, 23, 21). The constant 1 (key -291 as a whole) ends as four
pieces, one per block, each with benefit 1 (`pressure_search.py` prints `#1 edi(k16 b1) edi(k14 b1) edi(k14 b1)
ecx(k10 b1)`).

## Tried, no effect

- `*(int volatile*)&start` reads in the meat and apple tests: the amount is no longer cached, but the decrement
  becomes `add [mem], -1` and ebx goes to the building ID (ratio 0.60).
- A named `int amount = 1` (declared at the top, or assigned after the bread block), `+= sprite`,
  `resourceGiven = TRUE` first, `+= resourceGiven`: all compile to the same code as now. The constant is propagated.
- The order of the current / start / building statements per block (16 combinations): moves instruction order
  only. The committed order is the best.
- `owner` declared inside the `if`: no.
- `pressure_search.py --auto --target "owner=mem,#1=ebx"`: 222 rewrites, 0 hits. It compiles the file on its own,
  not inside its unit.
- All 64 unit paddings give the same code.

## Idea not tried

The constant has to be one live range over the cheese, meat and apple blocks. A range is cut where the value is
not needed, so look for a form in which the 1 is used between the blocks (in the tests) or after the last one. The
original's `mov edi, ebx` at the end of the cheese and meat blocks is `resourceGiven = <the 1 in ebx>` at the end
of the block, while the bread block sets edi first. Not tried: writing the bread block differently from the other
three, and a loop over the four foods that the compiler unrolls.
