# Renames made in the sources

Fields and functions get meaningful names by editing the generated headers and sources by hand. Each TSV here lists
one such batch, so the same renames can be carried over to Ghidra and the next export keeps them.

## Fields (`fields-*.tsv`)

| column | meaning |
|---|---|
| `header` | header below `src/OpenSHC`, e.g. `Map/Units/Unit.hpp` (the Ghidra structure `/_HoldStrong/Map/Units/Unit`) |
| `offset` | field offset in hex |
| `oldName` / `newName` | the name before and after |
| `confidence` | `high` when the code makes the meaning unambiguous, `medium` when it is strong but not conclusive |
| `evidence` | where the meaning comes from |

Apply with `tools/mcp/ghidra_scripts/applyfieldrenames.py`.

## Functions (`functions-*.tsv`)

| column | meaning |
|---|---|
| `address` | function address in the original executable |
| `oldName` / `newName` | the name before and after |
| `confidence`, `evidence` | as for fields |

Apply with `tools/mcp/ghidra_scripts/applyfunctionrenames.py`.

## Enum values (`enums-*.tsv`)

| column | meaning |
|---|---|
| `header` | header below `src/OpenSHC` that declares the enum |
| `enum` | the root enum; its Int/Short/Byte variants in Ghidra hold the same values and are renamed with it |
| `value` | the enumerator's value |
| `oldName` / `newName`, `confidence`, `evidence` | as for fields |

Apply with `tools/mcp/ghidra_scripts/applyenumrenames.py`.

## Unit state enums (`unitstates-*.tsv`)

`Unit::state` is a `UnitStateUnion`: the generic `UnitState` keeps the states every unit shares (0, 100 and up), and
each unit type has its own enum `UnitState_<Name>` for the values whose meaning depends on the type, named after what
the unit's `Update<Name>` function does in that state.

| column | meaning |
|---|---|
| `header`, `enum` | the enum's header below `src/OpenSHC` and its name |
| `member` | the `UnitStateUnion` member for that unit type |
| `unitType`, `value` | the unit type and the state value |
| `oldName` | the generic placeholder (`US_STATE_3Unk`), the bare number, or the earlier per-unit name it replaces |
| `newName`, `confidence`, `evidence` | as for fields |

Apply with `tools/mcp/ghidra_scripts/applyunitstateenums.py`. Unlike the rename scripts it creates the enums: each gets
exactly the TSV's values, `UnitStateUnion` is rebuilt from the TSV's members, and `Unit::cachedState` and
`Unit::stateAfterTypeChange` become `UnitStateUnion`. The placeholders `US_IDLEUnk` ... `US_UNKNOWN_16` (1-16) were
deleted from `UnitState` and its Int/Short variants by hand.

The scripts run from the Script Manager and ask for the TSV. They rename an item only while it still has `oldName`
and skip items that already have `newName`, so running them twice is harmless.
