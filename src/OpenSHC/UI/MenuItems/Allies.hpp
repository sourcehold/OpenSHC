/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/Allies.hpp'
*/

#pragma once

#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/Resources/ResourceTypeMin1.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Allies {

            using OpenSHC::Game::Resources::ResourceType;
            using OpenSHC::Game::Resources::ResourceTypeMin1;

            void __cdecl RecalculateAllies();

            void __cdecl BuildEnemyPlayerList();

            void __cdecl MenuItemRenderFunction_Allies_Main(int param_1, ...);

            void __cdecl ProcessAllyAcceptsRequest(int param_1, int param_2);

            void __cdecl ProcessAllyDeniesAttackOrAidRequest(int param_1, int param_2);

            void __cdecl ProcessAllyRequestAttackDefense(
                int targetPlayerID, int playerID, int requestedByPlayerID, int param_4);

            void __cdecl ProcessPlayerRequestsGoodsFromAlly(
                int askedPlayerID, ResourceTypeMin1 requestedResource, int amount, int askee);

            void __cdecl ProcessPlayerSendGoodsToAlly(
                int receiverPlayerID, ResourceType requestedResource, int amount, int senderPlayerID);

            void __cdecl ProcessAllyDeniesRequest(int param_1, int param_2);

            void __cdecl MenuItemActionHandler_Allies_Main(int param_1, ...);

        } // namespace Allies
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
