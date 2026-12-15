#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Game::Player::Enums::SMFS_NO_ARMORY;
        using OpenSHC::Game::Player::Enums::SMFS_NO_GRANARY;
        using OpenSHC::Game::Player::Enums::SMFS_NO_SPACE_IN_ARMORY;
        using OpenSHC::Game::Player::Enums::SMFS_NO_SPACE_IN_GRANARY;
        using OpenSHC::Game::Player::Enums::SMFS_NO_SPACE_IN_STOCKPILE;
        using OpenSHC::Game::Player::Enums::SMFS_NO_STOCKPILE;
        using OpenSHC::Game::Player::Enums::SMFS_NO_STORAGE_BUILDING;
        using OpenSHC::Game::Player::Enums::SMFS_NO_STORAGE_SPACE;
        using OpenSHC::Game::Player::Enums::StorageMarketFailStateEnum;
        using OpenSHC::Map::Buildings::BuildingType;

        // FUNCTION: STRONGHOLDCRUSADER 0x00465DB0
        void BuildingAndStatusMenu::SetStorageMarketFailState(StorageMarketFailStateEnum state, ResourceType resource)
        {
            BuildingType const _building
                = MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingStorageTypeForResourceType,
                    DAT_BuildingsState::ptr)(resource);
            int const _playerSlot = DAT_GameSynchronyState::instance.currentPlayerSlotID;
            DWORD const _currentTime = timeGetTime();
            DAT_GameState::instance.playerDataArray[_playerSlot].timeStorageMarketFailState = _currentTime;
            if (state == SMFS_NO_STORAGE_BUILDING) {
                if (_building == OpenSHC::Map::Buildings::BT_STOCKPILE) {
                    DAT_GameState::instance.playerDataArray[_playerSlot].storageMarketFailState = SMFS_NO_STOCKPILE;
                }
                if (_building == OpenSHC::Map::Buildings::BT_GRANARY) {
                    DAT_GameState::instance.playerDataArray[_playerSlot].storageMarketFailState = SMFS_NO_GRANARY;
                }
                if (_building == OpenSHC::Map::Buildings::BT_ARMORY) {
                    DAT_GameState::instance.playerDataArray[_playerSlot].storageMarketFailState = SMFS_NO_ARMORY;
                }
            } else if (state == SMFS_NO_STORAGE_SPACE) {
                if (_building == OpenSHC::Map::Buildings::BT_STOCKPILE) {
                    DAT_GameState::instance.playerDataArray[_playerSlot].storageMarketFailState
                        = SMFS_NO_SPACE_IN_STOCKPILE;
                }
                if (_building == OpenSHC::Map::Buildings::BT_GRANARY) {
                    DAT_GameState::instance.playerDataArray[_playerSlot].storageMarketFailState
                        = SMFS_NO_SPACE_IN_GRANARY;
                }
                if (_building == OpenSHC::Map::Buildings::BT_ARMORY) {
                    DAT_GameState::instance.playerDataArray[_playerSlot].storageMarketFailState
                        = SMFS_NO_SPACE_IN_ARMORY;
                }
            } else {
                DAT_GameState::instance.playerDataArray[_playerSlot].storageMarketFailState = state;
            }
        }

    }
}
}
