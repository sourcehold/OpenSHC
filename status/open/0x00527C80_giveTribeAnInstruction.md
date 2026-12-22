# giveTribeAnInstruction (0x00527C80)

- Score: **66.4%**
- Source: `src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp`

## Status line

frame 0x20 vs 0x1c: the disband price packs into id's home instead of tribeID's, and the id copy and the loop counters take two slots where the original shares one; SHOOT_TARGET tail merged into UNIT_ATTACK_UNIT, register allocation; delta 59 -> 44 after an agent pass that was cut off (variants scored in the open note)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)

## Recovered from a cut-off agent (2026-12-22: 66.3 -> 66.4; delta 59 -> 44, kind 0.9227 -> 0.9351)

The agent ran out of usage before reporting; its seven variants were scored afterwards and `v5.cpp` is applied
(the push / pop count of the frame is now the original's but for the eight pops of two missing exits:
`pop 80/72, ret 20/18`). Still open by the counts: two exit blocks (`ret 20/18`), `jl 23/19` against `jg 3/6`
(compares written the other way round), `xor 39/43`, `cmp 219/213` against `test 27/30`. Its slot probe
outputs (`base.slots`, `v6.slots`) and edit scripts (`e3.py` .. `mk6.py`) are in its scratch folder.
