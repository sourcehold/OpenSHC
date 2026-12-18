/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems_Func {

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004F6A60,
            &OpenSHC::UI::MenuItems::MenuItemActionHandler_General_DisplayConditionalText)
        MenuItemActionHandler_General_DisplayConditionalText;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004F6A70,
            &OpenSHC::UI::MenuItems::MenuItemActionHandler_General_RemoveConditionalTextOrReleaseHoverUnk)
        MenuItemActionHandler_General_RemoveConditionalTextOrReleaseHoverUnk;

    } // namespace MenuItems_Func
} // namespace UI
} // namespace OpenSHC
