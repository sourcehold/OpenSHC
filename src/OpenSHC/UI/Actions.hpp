/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Actions.hpp'
*/

#pragma once

#include "OpenSHC/Game/Player/Enums/StorageMarketFailStateEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
namespace OpenSHC {
namespace UI {
    namespace Actions {

        using OpenSHC::Game::Player::Enums::StorageMarketFailStateEnum;
        using OpenSHC::Game::Resources::ResourceType;

        void __cdecl LaunchSinglePlayerGameUnk(int param_1);

        void __cdecl PlaceUnit();

        void __cdecl LaunchSkirmishGame(int* whichCastle);

        void __cdecl SetStorageMarketFailState(StorageMarketFailStateEnum state, ResourceType resource);

    } // namespace Actions
} // namespace UI
} // namespace OpenSHC
