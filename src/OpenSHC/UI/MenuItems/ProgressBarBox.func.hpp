/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/ProgressBarBox.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/ProgressBarBox.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace ProgressBarBox_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004950B0,
                &OpenSHC::UI::MenuItems::ProgressBarBox::
                    MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic)
            MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x00495800,
                &OpenSHC::UI::MenuItems::ProgressBarBox::ShowProgressBarSaveLoadDialog)
            ShowProgressBarSaveLoadDialog;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00495840,
                &OpenSHC::UI::MenuItems::ProgressBarBox::ProgressBarRelated)
            ProgressBarRelated;

        } // namespace ProgressBarBox_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
