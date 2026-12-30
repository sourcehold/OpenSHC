// Two functions that nothing calls. The linker drops them (/OPT:REF), but not without a trace: it sorts the import
// address table with an unstable sort over every import it met, also those it drops, so each one moves the others.
// The original's order of its KERNEL32 and other imports only comes out with the imports these functions bring in. Only
// the Original preset has them (OPENSHC_ORIGINAL_LAYOUT, CMakeLists.txt).
// docs/wiki/import-order.md has the rule and the evidence.

#if defined(OPEN_SHC_EXE) && defined(OPENSHC_ORIGINAL_LAYOUT)

#include <direct.h>

#ifdef UNICODE
// the language versions take _write behind OS.cpp's _strlwr, and in front of _chdir
#pragma comment(linker, "/include:__write")
#endif

// Certain: the original's linker took _chdir's object from the runtime library behind _write and in front of
// _invalid_parameter_noinfo, so an unused function of the game called _chdir. What else the function did is unknown.
int unusedChangeDirectory(char const* path) { return _chdir(path); }

// Certain: the linker met one import of a DLL that the exe does not import, from a library between ole32.lib and
// binkw32.lib, which leaves OLEAUT32.dll. Which function it was cannot be told, as only the DLL's name counts:
// SysFreeString is a stand-in.
extern "C" __declspec(dllimport) void __stdcall SysFreeString(wchar_t*);
void unusedOleAutomationCall(wchar_t* string) { SysFreeString(string); }

#endif
