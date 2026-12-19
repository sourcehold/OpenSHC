#Applies enum value renames listed in a TSV (header, enum, value, oldName, newName) to the program.
#Each rename is applied to the root enum and to its Int/Short/Byte variants, which hold the same values. A value is
#renamed only while it still has oldName; values that already have newName are skipped, so the script can be run
#again safely.
#@author
#@category _OPENSHC.TOOLS
#@keybinding
#@menupath
#@toolbar
#@runtime PyGhidra

import csv

from ghidra.program.model.data import Enum

ROOT = "/_HoldStrong"


def run():
    tsv = askFile("Enum value renames TSV", "Apply")
    with open(tsv.getAbsolutePath(), encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    # header folders and Ghidra categories can differ in case (Audio/mss vs Audio/MSS)
    enums = {}
    for dt in currentProgram.getDataTypeManager().getAllDataTypes():
        if isinstance(dt, Enum):
            enums[dt.getPathName().lower()] = dt
    renamed = skipped = 0
    problems = []
    transaction = currentProgram.startTransaction("Apply enum value renames")
    try:
        for row in rows:
            folder = row["header"].rsplit("/", 1)[0] if "/" in row["header"] else ""
            base = ("%s/%s/%s" % (ROOT, folder, row["enum"])).lower()
            value = int(row["value"], 0)
            old, new = row["oldName"], row["newName"]
            targets = [enums[path] for path in (base, base + "int", base + "short", base + "byte") if path in enums]
            if not targets:
                problems.append("no enum %s" % base)
                continue
            for enum in targets:
                if enum.contains(new) and enum.getValue(new) == value:
                    skipped += 1
                    continue
                if not enum.contains(old) or enum.getValue(old) != value:
                    problems.append("%s: no %s = %d" % (enum.getName(), old, value))
                    continue
                comment = enum.getComment(old)
                enum.remove(old)
                enum.add(new, value, comment)
                renamed += 1
    finally:
        currentProgram.endTransaction(transaction, True)
    for p in problems:
        printerr(p)
    print("renamed %d, already renamed %d, problems %d" % (renamed, skipped, len(problems)))


run()
