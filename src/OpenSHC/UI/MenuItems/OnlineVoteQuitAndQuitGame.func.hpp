/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/OnlineVoteQuitAndQuitGame.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/OnlineVoteQuitAndQuitGame.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace OnlineVoteQuitAndQuitGame_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00493850,
                &OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                    MenuItemRenderFunction_OnlineVoteQuitAndQuitGame_Main)
            MenuItemRenderFunction_OnlineVoteQuitAndQuitGame_Main;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00494950,
                &OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                    MenuItemActionHandler_General_LaunchOrQuitMultiplayerGameUnk)
            MenuItemActionHandler_General_LaunchOrQuitMultiplayerGameUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00495860,
                &OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::
                    MenuItemActionHandler_OnlineVoteQuitAndQuitGame_Main)
            MenuItemActionHandler_OnlineVoteQuitAndQuitGame_Main;

        } // namespace OnlineVoteQuitAndQuitGame_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
