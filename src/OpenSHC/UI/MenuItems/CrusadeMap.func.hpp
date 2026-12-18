/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/CrusadeMap.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/CrusadeMap.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace CrusadeMap_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004D8DF0,
                &OpenSHC::UI::MenuItems::CrusadeMap::MenuItemRenderFunction_General_CrusadeMapAndEndscreen)
            MenuItemRenderFunction_General_CrusadeMapAndEndscreen;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004D8EC0,
                &OpenSHC::UI::MenuItems::CrusadeMap::MenuItemActionHandler_CrusadeMap_Main)
            MenuItemActionHandler_CrusadeMap_Main;

        } // namespace CrusadeMap_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
