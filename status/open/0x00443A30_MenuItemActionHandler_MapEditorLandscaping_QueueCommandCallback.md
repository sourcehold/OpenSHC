# MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback (0x00443A30)

- Score: **99.9%**
- Source: `src/OpenSHC/UI/MenuItems/MapEditorLandscaping/MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback.cpp`

## Status line

rewritten from the listing; one difference left: at the click test the orientation is loaded last of the four values, second in the original

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/MapEditorLandscaping/MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/MapEditorLandscaping/MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/MapEditorLandscaping/MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_queue`)

**Order of the four loads at the click test.** Original: `cmp [leftClickStart], ebx; mov ebp, [snap];
mov ebx, [orientation]; mov esi, [mouseTileY]; mov edi, [mouseTileX]; je`. Ours: ebp, esi, edi, ebx.

- `sched_probe.py --all`: our IL is snap, Y, X, `cmp`, orientation; the scheduler only moves the `cmp` to the
  front (higher priority), the rest keeps IL order. The original's IL therefore has the orientation load in front
  of the Y and X loads, and all three behind the `cmp` (the `cmp` reads ebx as the zero register, the
  orientation is loaded into ebx).
- `tuple_dump.py --at final,preencode`: reads written in both arms are still in the arms at `final` and are
  hoisted between `final` and `preencode`. Each hoisted load goes above the `cmp` when it does not depend on it,
  otherwise between `cmp` and `je`. So with all four reads in both arms (any order) the result is again ebp,
  esi, edi above the `cmp` and ebx below it: same order as now.
- All four reads in front of the test (snap, orientation, Y, X): the order is the original's, but the `cmp`
  comes after the orientation load in IL and is `cmp [mem], 0` (one byte longer; the zero register is gone).
  Evaluating the test into a `bool` / `BOOLEnum` in front of the reads puts the `cmp` first in the listing but it
  stays `cmp [mem], 0`.
- Y and X in the arms with snap in front changes the allocation (snap leaves ebp, 512 instructions).

Open question: what keeps the Y and X loads behind the `cmp` in the original (in ours a hoisted load only stays
there when the `cmp` reads its register).

Not looked at in this pass: the logic layer index in eax (ours edx) and the big rocks' `lea` operand order.

Sweep (2026-12-24, scratch folder `qc3`): three identical arms with tests on tileX / tileY / snap around each
one-line statement from line 115 to 175 (63 variants): none moves the four loads at the click test (5 rows at
best, the current form).

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

Placement of the four reads (2026-12-24, scratch folders `qc4`-`qc6`): every split of snap / orientation / Y / X
between "in front of the test" (any order) and "in both arms", with and without the test in a BOOL local first
(130 variants). All four in front in the order snap, orientation, Y, X gives the original's load order
(ebp, ebx, esi, edi) and only one real row is left: `cmp [leftClickStart], 0x0` where the original has
`cmp [..], ebx` (unit ratio 0.9134 against the current 0.9154; one byte longer). The test written into a local
in front of the reads (`bool const click = ... != 0;`, also int / negated, before or after the snap read) puts the
compare first but keeps the immediate. Three arms (tests on snap / tileX / tileY) around each one-line
statement of lines 61-200 of both forms (213 variants): the immediate stays. What is missing is the zero's
register piece reaching that compare.

Why the compare loses its register zero when the reads come first (`tuple_dump.py --at codegen,regalloc`): the test
written into a local in front of the reads (`Cb_pre`) is already sunk to the branch at `codegen` (`cmp` line 119 after
the four reads of lines 120-123), so at allocation the orientation load into ebx precedes the compare and the zero
cannot stay in ebx; the scheduler then leaves the `cmp [mem], 0` in place. The original therefore had the compare
in front of the orientation load in IL. Every placement of the reads (front / both arms, all orders) is covered by
`qc4`; none gives that IL.

`_ReadWriteBarrier()` (fgootje-43's lever) with the test in a bool / BOOL / int local in front of it and the reads
behind it (three placements, scratch folder `qc7`): the compare cannot sink, but c2 then materialises it as a value
(`xor eax, eax; ...; setne`, 511 instructions). Not usable.

Read-write barrier sweep (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement, scratch folder `rwb`): none above 0.9154.

Barriers among the four reads of the all-in-front form (`Q_soyx__0`, every subset of the five gaps, scratch folder
`qc8`, 31 variants): all 0.9134, the compare keeps its literal 0.
