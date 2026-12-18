/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Drawing.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/Drawing.hpp"

#include "WinDef.h"
#include "ddraw.h"
#include "winnt.h"
namespace OpenSHC {
namespace UI {
    namespace Drawing_Func {

        MACRO_FUNCTION_RESOLVER(uint(__cdecl*)(int red, int green, int blue), false, Address::SHC_3BB0A8C1_0x00467850,
            &OpenSHC::UI::Drawing::TransformToCurrentModeColor)
        TransformToCurrentModeColor;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00467890, &OpenSHC::UI::Drawing::InitializeColors)
        InitializeColors;

        MACRO_FUNCTION_RESOLVER(HRESULT(__stdcall*)(DDSURFACEDESC* displayDesc, LPVOID userParam), false,
            Address::SHC_3BB0A8C1_0x00467BC0, &OpenSHC::UI::Drawing::EnumDisplayModesCallback)
        EnumDisplayModesCallback;

    } // namespace Drawing_Func
} // namespace UI
} // namespace OpenSHC
