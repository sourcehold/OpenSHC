#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D02F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D00A0
    BOOLEnum AICState::hasNotEnoughSupplies(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                    .id
                == 0
            && DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_WOOD]
                < DAT_BuildingsState.buildingCosts[Map::Buildings::BT_MARKETPLACE].requiredWood
            && DAT_GameState.playerDataArray[playerID].noLabourerBuildingCount < 1)
            return TRUE;
        if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY].id
                == 0
            && DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_WOOD]
                < DAT_BuildingsState.buildingCosts[Map::Buildings::BT_GRANARY].requiredWood
            && DAT_GameState.playerDataArray[playerID].noLabourerBuildingCount <= 1)
            return TRUE;
        if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] <= 0
            && DAT_GameState.playerDataArray[playerID].popularity <= ASSH_MAX_POPULARITY
            && DAT_GameState.playerDataArray[playerID].totalFood <= 0)
            return TRUE;
        return FALSE;
    }
}
}
