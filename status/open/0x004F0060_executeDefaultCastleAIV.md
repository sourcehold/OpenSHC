# executeDefaultCastleAIV (0x004F0060)

- Score: **99.7%**
- Source: `src/OpenSHC/AI/AIVState/executeDefaultCastleAIV.cpp`

## Status line

Size-exact, counts and kinds equal (971 instructions). The build status store is written in every arm of the missing-building chain (the step's address then holds ebp for the whole loop, as in the original; MSVC merges the stores), aivID and aiType are declared in front of the counters, the grid Y is read in both search arms. Left: at the join the original computes and stores x * 5 before y * 5 (two instructions in the other order)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AIVState/executeDefaultCastleAIV.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AIVState/executeDefaultCastleAIV.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AIVState/executeDefaultCastleAIV.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 60.0 -> 99.7; delta 27 -> 0, kind 1.0, 971 instructions, size-exact)

1. **`buildStatus = AIVBSS_unbuilt` written in every arm of the "next missing building" chain** (21 arms),
   not once after it. Before: mapper esi, buildingSize edi, stockpiles ebp (key 50), tile ebx (32); the step's
   address `&aivs[aivID].aivBuildingSteps[step]` (key -264) lost and was spilled. The original has that address
   in ebp for the whole loop, tile in ebx, stockpiles as a later piece with a stack home. With the store in each
   arm the address has two references per arm (about +16 per arm) and outranks both. MSVC merges the 21 stores
   into one behind the last arm, where the original has it (0x4F0825).
2. Declaration order `aivID`, `aiType`, then the counters: the entry block (`mov ebp, 1` ahead of the aivID
   load, `xor ebx, ebx` after `sub eax, ebp`, `lea edx, [ebp + 7]`).
3. Statement order in the AI arms follows the original's store order (the last six of each arm; wolf: inns
   before breweries; snake: tanners before blacksmiths).
4. `int gridY` assigned in both grid-search arms and tested once after them: each arm hands `this` over in edx
   and the two loads merge into one.
5. `y = gridY * 5` in front of `x = ... * 5`: the original's registers.

## Still open (after this pass)

One hunk of two instructions at the join: the original has `lea edx, [eax+eax*4]; lea ecx, [ecx+ecx*4];
mov [x], edx; mov [y], ecx`, ours the y `lea` and the y store first. With x written first in the source, x takes
eax in place and its store is shared with the three stockpile arms (9 hunks). Tried: const temporaries, a
`gridX` local in both arms, dead address-taking of x and y, the Y test duplicated into the arms, the arms
swapped.

Seen: the ebx charge here (700) is the byte-constrained constants 0, 1 and 3; because of it the first candidate
that needs a callee-saved register with ebp legal takes ebp. Entry block stores come out in declaration order
after the first compare; a constant's load sits where it is first used as a register operand.
