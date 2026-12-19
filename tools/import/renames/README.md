# Renames made in the sources

The generated headers are edited by hand when fields get meaningful names. Each TSV here lists such a batch, one
row per field:

| column | meaning |
|---|---|
| `header` | header below `src/OpenSHC`, e.g. `Map/Units/Unit.hpp` (the Ghidra structure `/_HoldStrong/Map/Units/Unit`) |
| `offset` | field offset in hex |
| `oldName` / `newName` | the name before and after |
| `confidence` | `high` when the code makes the meaning unambiguous, `medium` when it is strong but not conclusive |
| `evidence` | where the meaning comes from |

To carry a batch over to Ghidra, so the next export keeps the names, run
`tools/mcp/ghidra_scripts/applyfieldrenames.py` from the Script Manager and pick the TSV. It renames the field at each
offset only while it still has `oldName`, and skips fields that already have `newName`, so running it twice is harmless.
