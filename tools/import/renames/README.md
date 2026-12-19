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

Both scripts run from the Script Manager and ask for the TSV. They rename an item only while it still has `oldName`
and skip items that already have `newName`, so running them twice is harmless.
