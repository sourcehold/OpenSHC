# placeRock (0x004FB4D0)

- Score: **96.0%**
- Source: `src/OpenSHC/Map/TileMapState/placeRock.cpp`

## Status line

Counts and kinds equal (176 instructions); kind is a ushort parameter read as a word, lowest and the organism value share the parameter's slot, the height block is the original's including registers (match-driven: y and x reread through volatile so that named values hold ecx and edx and lowest stays in memory). Left: register names in the second loop and the last call (the scratch rotation is one position off there)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/placeRock.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/placeRock.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/TileMapState/placeRock.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Agent pass (2026-12-22: 93.5 -> 96.0; delta 2 -> 0, kind 1.0, 176 instructions)

1. `ushort kind` (header change): the original's `mov ax, word ptr [esp+0x20]` with no `movzx`. With `int kind`
   every non-volatile form loads a dword.
2. Separate locals `int lowest = 1000` and the organism value `rockID + 2000` (not `kind` reused): c2 packs both
   into the dead parameter's home slot.
3. `OrganismLayer[tile] = rockID + 2000` written inside the loop: the hoisted value lands after `index = 0`
   (`call; xor edi, edi; add eax, 0x7d0; mov [esp+0x20], eax`).
4. `lowest` must not get a register in the height block (the original has `sub eax, [lowest]` ...
   `add ebx, [lowest]`). In the plain form the re-split round makes a two-reference piece for it, legal in ecx
   only, and loads it. The piece is not created when a named candidate holds ecx across the computation; a
   plain copy of a parameter is copy-propagated, so y and x are reread through volatile
   (`uint const rockY = *(uint volatile*)&y;`) and the orientation is a local.

## Still open (after this pass)

Register names only, in the second loop and the last call: the organism reload in dx (original cx), `lea ecx`
(original `lea eax`), the last call's y / x in eax / ecx (original edx / eax). In ours y, x and the orientation
are candidates, so the scratch rotation is at another position when it reaches the second loop; from the
register sequence the original's y and x loads are rotation temporaries. What keeps `lowest` out of ecx in the
original without a candidate there is not found.

Alternatives in scratch `ag_rock/`: `f9b.cpp` (no volatile: an orientation local in front of the height; delta
0, kind 0.9773, one hunk: the pushes interleave differently, every register after the block is the original's)
and `s3.cpp` (volatile y and x, no orientation local).

Tried: dead address-taking of kind, lowest, highest, x or y (no change); other spellings of the height; the
height after `createRock`; `index` at the top; a separate counter for the second loop.

Seen: a volatile read that folds into a memory operand still consumes one step of the scratch rotation;
`T const v = *(T volatile*)&param;` makes a parameter's reload a named candidate at a chosen place.
