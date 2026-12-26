#This script exports .rdata literal strings and addresses into a file. 
# Labels are either default Ghidra labels or labels set by users.
#@author Gynt
#@category _OPENSHC.TOOLS.DECOMPILATION
#@keybinding 
#@menupath 
#@toolbar 
#@runtime PyGhidra

from ghidra.program.model.data import Array
import re
PATTERN = re.compile("[^a-zA-Z0-9_]+")
# The first address of the runtime library's .rdata: its strings get a pointer declaration only, because a definition
# would bring the literal into the game's objects, in front of the library's own.
LIBRARY_RDATA = 0x005ac12c
# "" and "fx\\" get a macro but no pointer: where the compiler has seen a pointer to such a short literal, it loads the
# literal from memory for an inline strcpy, while the original stores it as an immediate (resolveResourceFileName).
MACRO_ONLY = (0x005a5339, 0x005a5a2c)


l = getCurrentProgram().getListing()
roRange = getCurrentProgram().getMemory().getBlocks()[2].getAddressRange()
pragma_once = """#pragma once

""" 
sdump = pragma_once + '#include "OpenSHC/string-macros.hpp"\n\n'
sdump += """// __declspec(selectany) gives each pointer a section of its own: the compiler puts the literal's address in place of the
// pointer, and the linker drops the pointers nothing reads.

"""
mdump = pragma_once + """#define S_GM "gm\\\\"

#define S_FX "fx\\\\"

"""

def browse_to_string(cur):
	while True:
		if cur.getDataType().toString() in ["string", "TerminatedCString"]:
			break;
		if isinstance(cur.getDataType(), Array):
			if cur.getDataType().getDataType().toString() == "char":
				break;
		cur = l.getCodeUnitAfter(cur.getAddress())
	return cur

cur = l.getCodeUnitAt(roRange.getMinAddress())
while cur.getAddress() < roRange.getMaxAddress():
	cur = browse_to_string(cur)
	try:
		if cur.getLabel():
			s_label = PATTERN.sub("_", cur.getLabel())
			m_label = s_label.upper()
			v = cur.getValue().replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace('"', '\\"')
			if cur.getAddress().getOffset() not in MACRO_ONLY:
				sdump += "// 0x00" + hex(cur.getAddress().getOffset())[2:] + "\n"
				if cur.getAddress().getOffset() >= LIBRARY_RDATA:
					sdump += "extern char const * const " + s_label + ';' + "\n\n"
				else:
					sdump += "extern __declspec(selectany) char const * const " + s_label + ' = ' + m_label + ';' + "\n\n"
			mdump += "// STRING: STRONGHOLDCRUSADER 0x00" + hex(cur.getAddress().getOffset())[2:] + "\n"
			mdump += "#define "+ m_label + ' "' + v + '"' + "\n\n"
	except Exception as e:
		print("failed at: " + cur.getAddress().toString())
	finally:
		cur = l.getCodeUnitAfter(cur.getAddress())

dir = askDirectory("Select output dir", "Choose")
with open(str(dir) + "/string-literals.hpp", "wb") as f:
	f.write(sdump.encode('utf-8'))
with open(str(dir) + "/string-macros.hpp", "wb") as f:
	f.write(mdump.encode('utf-8'))
