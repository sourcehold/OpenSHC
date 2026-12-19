#Applies struct field renames listed in a TSV (header, offset, oldName, newName) to the program's data types.
#The header column is the path below src/OpenSHC, e.g. Map/Units/Unit.hpp, which maps to /_HoldStrong/Map/Units/Unit.
#Rows whose field already carries the new name are skipped, so the script can be run again safely.
#@author
#@category _OPENSHC.TOOLS
#@keybinding
#@menupath
#@toolbar
#@runtime PyGhidra

import csv

import java.util

from ghidra.program.model.data import CategoryPath, Structure

ROOT = "/_HoldStrong"


def find_structure(dtm, header):
    path = header[:-len(".hpp")] if header.endswith(".hpp") else header
    parts = path.split("/")
    category = ROOT + "/" + "/".join(parts[:-1])
    dt = dtm.getDataType(CategoryPath(category), parts[-1])
    if isinstance(dt, Structure):
        return dt
    # header folders and Ghidra categories can differ in case (Audio/mss vs Audio/MSS)
    found = java.util.ArrayList()
    dtm.findDataTypes(parts[-1], found)
    for candidate in found:
        if isinstance(candidate, Structure) and candidate.getCategoryPath().getPath().lower() == category.lower():
            return candidate
    return None


def run():
    tsv = askFile("Field renames TSV", "Apply")
    dtm = currentProgram.getDataTypeManager()
    renamed = skipped = 0
    problems = []
    with open(tsv.getAbsolutePath(), encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    transaction = currentProgram.startTransaction("Apply field renames")
    try:
        for row in rows:
            header, old, new = row["header"], row["oldName"], row["newName"]
            offset = int(row["offset"], 16)
            struct = find_structure(dtm, header)
            if struct is None:
                problems.append("no structure for %s" % header)
                continue
            component = struct.getComponentAt(offset)
            if component is None or component.getOffset() != offset:
                problems.append("%s: no field at 0x%X" % (header, offset))
                continue
            name = component.getFieldName() or component.getDefaultFieldName()
            if name == new:
                skipped += 1
                continue
            if name != old:
                problems.append("%s 0x%X: expected %s, found %s" % (header, offset, old, name))
                continue
            component.setFieldName(new)
            renamed += 1
    finally:
        currentProgram.endTransaction(transaction, True)
    for p in problems:
        printerr(p)
    print("renamed %d, already renamed %d, problems %d" % (renamed, skipped, len(problems)))


run()
