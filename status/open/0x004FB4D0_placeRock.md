# placeRock (0x004FB4D0)

- Score: **97.7%**
- Source: `src/OpenSHC/Map/TileMapState/placeRock.cpp`

## Status line

counts, kinds, slots and the second loop equal; left: in front of createRock the original has x in edx and the orientation in eax, ours x in eax (named) and the orientation in edx (temporary)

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

## Findings (2026-12-23; scratch folder `me_rock`)

96.0 -> 97.7. `regassign_probe.py` on the second loop: the row temporary (`lea r, [eax + eax*2]`) took ecx where
the original has eax, and the three temporaries behind it followed. The same temporary in the first loop takes
eax on both sides and leaves the pointer at ecx; so the original has scratch steps between the two loops that
ours lacked. The match-driven block in front of createRock held y, x and the orientation in named values (no
steps). With the orientation passed as `this->rockOrientation` it is a temporary: ecx is busy with y, it takes
edx, the pointer is back at eax, and the second loop and the final call have the original's registers.

Left (three instructions): the original has x in edx and the orientation in eax at the call. Tried: x as the
temporary and the orientation named (the load of x then comes after y is pushed and takes ecx); x and y both
plain with the orientation named (lowest gets ecx, as the old comment warned); the orientation declared in
front of the height (the division moves behind the first push).

Added 2026-12-23: the orientation in a multi-defined local (three vanishing arms) behind the x read gives the
call block exactly but the second loop loses its rotation step again (8 rows). x assigned inside the argument
list: unchanged. x read while half the height range is still in eax (range or half as a named value, x declared
in between or in front of the height): 58 rows.
