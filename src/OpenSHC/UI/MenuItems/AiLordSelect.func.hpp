/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/AiLordSelect.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/AiLordSelect.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace AiLordSelect_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004AE7C0,
                &OpenSHC::UI::MenuItems::AiLordSelect::ClearLobbyHoveredAI)
            ClearLobbyHoveredAI;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004AE7D0,
                &OpenSHC::UI::MenuItems::AiLordSelect::MenuItemActionHandler_AiLordSelect_Main)
            MenuItemActionHandler_AiLordSelect_Main;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004AE950,
                &OpenSHC::UI::MenuItems::AiLordSelect::MenuItemRenderFunction_AiLordSelect_Main)
            MenuItemRenderFunction_AiLordSelect_Main;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004AEA10,
                &OpenSHC::UI::MenuItems::AiLordSelect::SyncPlayerGroupArrays)
            SyncPlayerGroupArrays;

        } // namespace AiLordSelect_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
