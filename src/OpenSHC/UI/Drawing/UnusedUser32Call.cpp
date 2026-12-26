// A function that nothing calls, for the order of the import address table (see OS/UnusedImports.cpp).

#if defined(OPEN_SHC_EXE) && defined(OPENSHC_ORIGINAL_IMPORT_ORDER)

// Certain: the original's linker met one more USER32 import, which the exe does not have, between GetDC and
// GetCursorPos. getDeviceCapsAndSetup is the first to use GetDC, so an unused function behind it called that import.
// Which one it was cannot be told, as only the DLL's name counts: ShowCursor is a stand-in.
void unusedUser32Call(int show) { ShowCursor(show); }

#endif
