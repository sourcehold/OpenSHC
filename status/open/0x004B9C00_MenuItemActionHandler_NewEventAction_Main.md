# MenuItemActionHandler_NewEventAction_Main (0x004B9C00)

- Score: **97.4%**
- Source: `src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp`

## Status line

One instruction differs: the current event's address is formed with add where the original has lea, which moves the jump table's targets by a byte; the lea comes from the direct form (the compare and store through the CSE'd address), but that form swaps eax/ecx for the id and the address through the whole block (also with the compare reversed, == with else, or button -= 128)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/NewEventAction/MenuItemActionHandler_NewEventAction_Main.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_evt`)

One instruction: `lea eax, [eax + G]` in the original, `add eax, G` in ours. The `lea` means the field address
is a value of its own (a candidate used by the compare and the store) and the multiply in front of it a
temporary; with the pointer local of the current source both are one value and the add is done in place.
The direct form (`field != button - 128`, `field = button - 128`) gives the `lea`, but there the current event
ID is a candidate for the whole function (key 69) and is served before the address (40): the ID takes eax and
the address ecx, the reverse of the original, through the whole block (unit ratio 0.56). Three identical arms
around the store do not close a gap of 29, nor do arms that only the ID crosses (around the `maximum`
assignments). In the original the ID is a plain temporary at every use (ecx, then ecx, edx, eax in rotation).

Added 2026-12-23: a named row offset, a subscript on the field pointer and pointer arithmetic from the
neighbouring field all compile to the in-place `add`. Up to twelve identical arms around the store in the
direct form (tests on a global the function does not write) leave the event ID in eax; from five arms on one
instruction stays behind.
