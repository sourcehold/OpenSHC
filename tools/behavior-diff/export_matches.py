"""Export reccmp's original <-> recompiled address matches for behavior_diff.py.

usage (from reccmp/dll, with reccmp's own interpreter):
    .venv/Scripts/python.exe ../../tools/behavior-diff/export_matches.py --target STRONGHOLDCRUSADER matches.json

Writes every matched entity reccmp knows about - functions, vtables, global variables and
strings - with both addresses and sizes. behavior_diff.py needs the functions to find the
recompiled copy of each original function, and the rest to tell a pointer to our own vtable,
function or string apart from a real difference when it compares the memory both runs leave
behind.
"""

import argparse
import json
import logging

from reccmp.compare import Compare
from reccmp.compare.asm.equivalence import return_kind_from_symbol
from reccmp.project.detect import (
    RecCmpProjectException,
    argparse_add_project_target_args,
    argparse_parse_project_target,
)
from reccmp.types import EntityType, ImageId

KINDS = {
    EntityType.FUNCTION: "function",
    EntityType.VTABLE: "vtable",
    EntityType.DATA: "data",
    EntityType.POINTER: "data",
    EntityType.FLOAT: "data",
    EntityType.STRING: "string",
    EntityType.WIDECHAR: "string",
}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    argparse_add_project_target_args(parser)
    parser.add_argument("output", help="JSON file to write")
    args = parser.parse_args()
    logging.basicConfig(level=logging.WARNING, format="[%(levelname)s] %(message)s")

    try:
        target = argparse_parse_project_target(args)
    except RecCmpProjectException as e:
        logging.error("%s", e.args[0])
        return 1

    compare = Compare.from_target(target, ignore_missing_symbols=True, cache=True)

    rows = []
    for match in compare._db.get_matches():  # pylint: disable=protected-access
        kind = KINDS.get(match.entity_type)
        if kind is None:
            continue
        row = {
            "kind": kind,
            "name": match.best_name(),
            "orig": match.orig_addr,
            "recomp": match.recomp_addr,
            "orig_size": match.size(ImageId.ORIG),
            "recomp_size": match.size(ImageId.RECOMP),
        }
        if kind == "function":
            # The registers that carry the result, read off the decorated name the same way
            # reccmp's own --semantic-match does. A void function leaves junk in eax, so the
            # harness compares only what the function actually returns.
            returns = return_kind_from_symbol(match.get("symbol"))
            row["symbol"] = match.get("symbol")
            row["returns"] = {"eax": returns.eax, "edx": returns.edx, "st0": returns.st0}
        rows.append(row)

    with open(args.output, "w", encoding="utf-8") as f:
        json.dump(rows, f, indent=0)
    print(f"{len(rows)} matches written to {args.output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
