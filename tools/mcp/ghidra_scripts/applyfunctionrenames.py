#Applies function renames listed in a TSV (address, oldName, newName) to the program.
#A function is renamed only while it still has oldName; functions that already have newName are skipped, so the
#script can be run again safely.
#@author
#@category _OPENSHC.TOOLS
#@keybinding
#@menupath
#@toolbar
#@runtime PyGhidra

import csv

from ghidra.program.model.symbol import SourceType


def run():
    tsv = askFile("Function renames TSV", "Apply")
    with open(tsv.getAbsolutePath(), encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    renamed = skipped = 0
    problems = []
    transaction = currentProgram.startTransaction("Apply function renames")
    try:
        for row in rows:
            address = toAddr(int(row["address"], 16))
            function = getFunctionAt(address)
            if function is None:
                problems.append("no function at %s" % address)
                continue
            name = function.getName()
            if name == row["newName"]:
                skipped += 1
                continue
            if name != row["oldName"]:
                problems.append("%s: expected %s, found %s" % (address, row["oldName"], name))
                continue
            function.setName(row["newName"], SourceType.USER_DEFINED)
            renamed += 1
    finally:
        currentProgram.endTransaction(transaction, True)
    for p in problems:
        printerr(p)
    print("renamed %d, already renamed %d, problems %d" % (renamed, skipped, len(problems)))


run()
