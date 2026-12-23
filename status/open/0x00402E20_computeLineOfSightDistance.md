# computeLineOfSightDistance (0x00402E20)

- Score: **61.1%**
- Source: `src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp`

## Status line

register allocation: the original never enregisters height (adds 10 in its parameter slot) and keeps clearance in ebp, x in esi and this in ecx through the prologue; ours gives height ebp/ebx in every stepping loop, which shifts clearance, x and the step values and changes the tail merging of the two height-check arms in each loop

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/computeLineOfSightDistance.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, c2 colouring dumps; scratch folder `me_los`)

What the original does with its registers, read from the side-by-side listing:

- Entry: y ebx, x esi, clearance ebp (its zero also feeds the stores of 0), dY edi, then dX ebx. `this` stays in
  ecx until the first `this->lineOfSightClearanceSteps = clearance`. **height is never in a register at entry or
  in the two pre-loops**: `cmp [height], eax` with targetHeight loaded, `add [height], 10`.
- In every stepping loop height is loaded per check arm into the register the stepped coordinate just left
  (`mov eax, edi; sub eax, [x]; mov edi, [height]`), and used twice from there.
- Mode 3 loop: clearance stays in ebp (`test ebp, ebp; sub ebp, 1`), lastTile is compared from memory.
  Mode 0 loop: lastHeight lives in ebx across iterations, which is why its two check arms merge from `cdq` on
  (seven `idiv` in the original, eight in ours).

That is the picture of height as a candidate that lost everywhere except in two-reference pieces inside the
arms. In ours (`color_probe.py`, rounds): the whole webs of height (-3) and clearance (-23) both fail round
one; in round two a height piece with 17 references over the entry and all four loops is served with only ebp
legal (key 34), then dX takes ebx, clearance esi (key 33, round four) and x is left with ecx alone. One point of
key decides the function.

Tried:

- `*(int volatile*)&height += 10` (applied): `add [height], 10` as in the original, piece key 34 -> 32, still
  served. Marginally better in reccmp.
- the entry compare volatile as well: the long piece is gone and height has the original's two-reference pieces,
  but a volatile compare is never fused (`mov r, [height]; cmp r, eax`) and dX / dY / clearance move to other
  registers (unit ratio 0.70).
- dead address-taking of height: the loops reload height per arm as in the original (delta 17 -> 13), but the
  whole web gets key 71 and edi in round one, so the entry is worse (0.76).
- a volatile parameter: every mention is its own load.
- operand order of the height compares (`jge` in place of `jle`), the start position read as a struct over the
  parameters or through `&y + 1` (folded back to the parameters), the loops written inside their branches without
  the mode variable (same instructions, block order far off: the mode variable is right), one volatile load per
  check arm (the arms merge too far: six `idiv`).

Next: make the round-two height piece fail without touching its instructions, that is get clearance (or
anything else) into ebp before it: more weight for clearance in the entry web, or one reference less for height
in a place that leaves no instruction.

Added 2026-12-23: sweep of vanishing tests (clearance, x, y, `(int)this`, targetHeight around four one-line
statements): 248 rows at best against 258. A memory home for `height` through dead address-taking with a plain
`height += 10`: 307 rows; the first compare still loads height into a register where the original compares in
memory.
