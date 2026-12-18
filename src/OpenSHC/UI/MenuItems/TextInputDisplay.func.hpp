/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/TextInputDisplay.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/TextInputDisplay.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace TextInputDisplay_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0047CC10,
                &OpenSHC::UI::MenuItems::TextInputDisplay::MenuItemActionHandler_General_TextInputDisplay)
            MenuItemActionHandler_General_TextInputDisplay;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0047CCA0,
                &OpenSHC::UI::MenuItems::TextInputDisplay::MenuItemRenderFunction_General_TextInputDisplay)
            MenuItemRenderFunction_General_TextInputDisplay;

        } // namespace TextInputDisplay_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
