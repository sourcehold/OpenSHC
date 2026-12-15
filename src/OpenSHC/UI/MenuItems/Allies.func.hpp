/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/Allies.func.hpp'
*/

#pragma once

#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/Resources/ResourceTypeMin1.hpp"
#include "OpenSHC/UI/MenuItems/Allies.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Allies_Func {

            using OpenSHC::Game::Resources::ResourceType;
            using OpenSHC::Game::Resources::ResourceTypeMin1;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004AC570,
                &OpenSHC::UI::MenuItems::Allies::RecalculateAllies)
            RecalculateAllies;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004AC650,
                &OpenSHC::UI::MenuItems::Allies::BuildEnemyPlayerList)
            BuildEnemyPlayerList;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004AC7A0,
                &OpenSHC::UI::MenuItems::Allies::MenuItemRenderFunction_Allies_Main)
            MenuItemRenderFunction_Allies_Main;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, int param_2), false, Address::SHC_3BB0A8C1_0x004AD110,
                &OpenSHC::UI::MenuItems::Allies::ProcessAllyAcceptsRequest)
            ProcessAllyAcceptsRequest;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, int param_2), false, Address::SHC_3BB0A8C1_0x004AD1E0,
                &OpenSHC::UI::MenuItems::Allies::ProcessAllyDeniesRequest2)
            ProcessAllyDeniesRequest2;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int targetPlayerID, int playerID, int requestedByPlayerID, int param_4), false,
                Address::SHC_3BB0A8C1_0x004AD2F0, &OpenSHC::UI::MenuItems::Allies::ProcessAllyRequestAttackDefense)
            ProcessAllyRequestAttackDefense;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int askedPlayerID, ResourceTypeMin1 requestedResource, int amount, int askee), false,
                Address::SHC_3BB0A8C1_0x004AD7C0, &OpenSHC::UI::MenuItems::Allies::ProcessPlayerRequestsGoodsFromAlly)
            ProcessPlayerRequestsGoodsFromAlly;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int receiverPlayerID, ResourceType requestedResource, int amount, int senderPlayerID),
                false, Address::SHC_3BB0A8C1_0x004ADDD0, &OpenSHC::UI::MenuItems::Allies::ProcessPlayerSendGoodsToAlly)
            ProcessPlayerSendGoodsToAlly;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, int param_2), false, Address::SHC_3BB0A8C1_0x004AE010,
                &OpenSHC::UI::MenuItems::Allies::ProcessAllyDeniesRequest)
            ProcessAllyDeniesRequest;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004B12D0,
                &OpenSHC::UI::MenuItems::Allies::MenuItemActionHandler_Allies_Main)
            MenuItemActionHandler_Allies_Main;

        } // namespace Allies_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
