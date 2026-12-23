# MenuItemRenderFunction_Chat_MostButtons (0x0047FD50)

- Score: **90.6%**
- Source: `src/OpenSHC/UI/MenuItems/Chat/MenuItemRenderFunction_Chat_MostButtons.cpp`

## Status line

name width declared at its loop, which gives it edi as in the original; left: player and name length swap ebx and ebp (ebp is pinned by player at ChoosePhysReg, cost 1600 against 301), and one push scheduled two instructions later in the label arm

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/Chat/MenuItemRenderFunction_Chat_MostButtons.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/Chat/MenuItemRenderFunction_Chat_MostButtons.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/Chat/MenuItemRenderFunction_Chat_MostButtons.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

Added 2026-12-23: three identical arms around the terminator store with tests on the player (two extra
references where the name length is not live) merge away cleanly and change nothing: player and name length
stay in ebp / ebx. This swap is not a serving order.
