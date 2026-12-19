#Creates the per-unit-type state enums listed in a TSV (header, enum, member, unitType, value, oldName, newName, ...) and
#rebuilds UnitStateUnion from them. Each enum gets the TSV's values exactly, in its root and Short variants (and its Int
#variant where one exists); Unit::cachedState and Unit::stateAfterTypeChange become UnitStateUnion like Unit::state.
#Running it again rewrites the same values, so it is harmless.
#@author
#@category _OPENSHC.TOOLS
#@keybinding
#@menupath
#@toolbar
#@runtime PyGhidra

import csv
from collections import OrderedDict

from ghidra.program.model.data import CategoryPath, DataTypeConflictHandler, Enum, EnumDataType, Structure, Union

STATES = CategoryPath("/_HoldStrong/Map/Units/States")
UNITS = CategoryPath("/_HoldStrong/Map/Units")
# enums that existed under another name before the TSV
RENAMED = {"UnitState_Ox": "UnitState_OxState", "UnitState_Slinger": "UnitState_SlingerUnit",
           "UnitState_CageDog": "UnitState_DogUnit"}


def enum(dtm, name, old, size):
    dt = dtm.getDataType(STATES, name)
    if dt is None and old is not None:
        dt = dtm.getDataType(STATES, old)
        if dt is not None:
            dt.setName(name)
    if dt is None:
        dt = dtm.addDataType(EnumDataType(STATES, name, size, dtm), DataTypeConflictHandler.KEEP_HANDLER)
    return dt


def fill(e, values):
    for n in list(e.getNames()):
        e.remove(n)
    for value, name in values:
        e.add(name, value)


def run():
    tsv = askFile("Unit state enums TSV", "Apply")
    with open(tsv.getAbsolutePath(), encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    enums = OrderedDict()
    members = OrderedDict()
    for row in rows:
        enums.setdefault(row["enum"], []).append((int(row["value"], 0), row["newName"]))
        members[row["enum"]] = row["member"]
    dtm = currentProgram.getDataTypeManager()
    transaction = currentProgram.startTransaction("Apply unit state enums")
    try:
        for name, values in enums.items():
            old = RENAMED.get(name)
            fill(enum(dtm, name, old, 4), values)
            fill(enum(dtm, name + "Short", old and old + "Short", 2), values)
            variant = dtm.getDataType(STATES, name + "Int")
            if variant is None and old is not None:
                variant = dtm.getDataType(STATES, old + "Int")
                if variant is not None:
                    variant.setName(name + "Int")
            if isinstance(variant, Enum):
                fill(variant, values)
        union = dtm.getDataType(STATES, "UnitStateUnion")
        while union.getNumComponents() > 0:
            union.delete(0)
        union.add(dtm.getDataType(STATES, "UnitStateShort"), 2, "generic", None)
        for name, member in members.items():
            union.add(dtm.getDataType(STATES, name + "Short"), 2, member, None)
        unit = dtm.getDataType(UNITS, "Unit")
        for component in unit.getDefinedComponents():
            if component.getOffset() in (0x2C2, 0x2CC):
                name = "stateAfterTypeChange" if component.getOffset() == 0x2CC else component.getFieldName()
                unit.replaceAtOffset(component.getOffset(), union, 2, name, component.getComment())
    finally:
        currentProgram.endTransaction(transaction, True)
    print("enums %d, values %d, union members %d" % (len(enums), len(rows), len(members) + 1))


run()
