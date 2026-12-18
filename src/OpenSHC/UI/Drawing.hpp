/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Drawing.hpp'
*/

#pragma once

#include "WinDef.h"
#include "ddraw.h"
#include "winnt.h"
namespace OpenSHC {
namespace UI {
    namespace Drawing {

        uint __cdecl TransformToCurrentModeColor(int red, int green, int blue);

        void __cdecl InitializeColors();

        HRESULT __stdcall EnumDisplayModesCallback(DDSURFACEDESC* displayDesc, LPVOID userParam);

    } // namespace Drawing
} // namespace UI
} // namespace OpenSHC
