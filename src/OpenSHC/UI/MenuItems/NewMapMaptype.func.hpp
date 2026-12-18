/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/NewMapMaptype.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/NewMapMaptype.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace NewMapMaptype_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0042F010,
                &OpenSHC::UI::MenuItems::NewMapMaptype::InitializeBasicMap)
            InitializeBasicMap;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0042F140,
                &OpenSHC::UI::MenuItems::NewMapMaptype::MenuItemRenderFunction_NewMapMaptype_Buttons)
            MenuItemRenderFunction_NewMapMaptype_Buttons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0042F2B0,
                &OpenSHC::UI::MenuItems::NewMapMaptype::MenuItemActionHandler_NewMapMaptype_Buttons)
            MenuItemActionHandler_NewMapMaptype_Buttons;

        } // namespace NewMapMaptype_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
