/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuModals/LoadMap.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuModals/LoadMap.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace LoadMap_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00493050,
                &OpenSHC::UI::MenuModals::LoadMap::SetupPreviewMinimapDataUnk)
            SetupPreviewMinimapDataUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int x, int y, int width, int height), false,
                Address::SHC_3BB0A8C1_0x00494210, &OpenSHC::UI::MenuModals::LoadMap::MenuModalRenderFunction_LoadMap)
            MenuModalRenderFunction_LoadMap;

        } // namespace LoadMap_Func
    } // namespace MenuModals
} // namespace UI
} // namespace OpenSHC
