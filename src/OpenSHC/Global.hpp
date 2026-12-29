/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Global.hpp'
*/

#pragma once

#include "OpenSHC/Rendering/Enums/DirectDrawStatus.hpp"

#include "WinDef.h"
#include "winnt.h"
namespace OpenSHC {
namespace Global {

    using OpenSHC::Rendering::Enums::DirectDrawStatus;

    void __cdecl PrintToDestination(wchar_t* destination, wchar_t const* format, ...);

    void __cdecl DoNothing();

    TCHAR* __cdecl GetStringBasedOnHardcodedMaps(TCHAR* mapName, int* hardcodedMapDescriptionGroupNum);
#ifdef UNICODE
    TCHAR* __cdecl GetStringBasedOnHardcodedMaps(char* mapName, int* hardcodedMapDescriptionGroupNum);
#endif

    DirectDrawStatus __cdecl DetectDXVersionByLoadingDDRAW();

    byte __cdecl TestOSVersion();

    int __cdecl ViewportBasedTileNumber();

    LRESULT __stdcall WindowMsgProcessingFunc(HWND windowHandle, UINT message, WPARAM wParam, LPARAM lParam);

    void __cdecl PlayJokeVideoBasedOnCurrentTimeAndPlayTime();

    int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);

} // namespace Global
} // namespace OpenSHC
