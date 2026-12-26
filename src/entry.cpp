
#ifdef OPEN_SHC_DLL

#include "lua.h"

extern "C" __declspec(dllexport) int __cdecl luaopen_OpenSHC(lua_State* L) { return 0; }

#endif

#ifdef OPEN_SHC_EXE

// The runtime's WinMainCRTStartup calls WinMain, which is OpenSHC::Global::WinMain. An alias instead of a forwarding
// function, so that the call goes there directly, as in the original, and no code of ours precedes the game's first
// function at the start of the image.
#pragma comment(linker, "/alternatename:_WinMain@16=?WinMain@Global@OpenSHC@@YGHPAUHINSTANCE__@@0PADH@Z")

#endif
