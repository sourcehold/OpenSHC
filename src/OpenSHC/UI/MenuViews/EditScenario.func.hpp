/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuViews/EditScenario.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuViews/EditScenario.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace EditScenario_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004B8050,
                &OpenSHC::UI::MenuViews::EditScenario::MenuView_General_DoInitial_OnlySetMenuXY)
            MenuView_General_DoInitial_OnlySetMenuXY;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004B8080,
                &OpenSHC::UI::MenuViews::EditScenario::MenuView_EditScenario_DoEveryFrame)
            MenuView_EditScenario_DoEveryFrame;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int textNumInGroup), false, Address::SHC_3BB0A8C1_0x004BA910,
                &OpenSHC::UI::MenuViews::EditScenario::RenderScenarioButtonWithText)
            RenderScenarioButtonWithText;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004BEC10,
                &OpenSHC::UI::MenuViews::EditScenario::MenuView_EditScenario_Prepare)
            MenuView_EditScenario_Prepare;

        } // namespace EditScenario_Func
    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC
