#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457B90
    // FUNCTION: STRONGHOLDCRUSADER 0x00457960
    void GameStateStructures::updatePrimaryBuildingPlayerDataReferences(uint buildingID)
    {
        int const playerID = DAT_BuildingsState.buildings[buildingID].owner;
        // the primary building entries follow each other, starting at the keep
        for (int entryIndex = 0; entryIndex < 20; ++entryIndex) {
            if (this->playerDataArray[playerID].buildingEntryInfos[entryIndex].id == buildingID) {
                this->playerDataArray[playerID].buildingEntryInfos[entryIndex].id = 0;
                break;
            }
        }
        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_STOCKPILE) {
            this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_STOCKPILE].id
                = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, Map::Buildings::BT_STOCKPILE);
        }
        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_GRANARY) {
            this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_GRANARY].id
                = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, Map::Buildings::BT_GRANARY);
        }
        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_ARMORY) {
            this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_ARMORY].id
                = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, Map::Buildings::BT_ARMORY);
        }
        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_BARRACKS) {
            this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_BARRACKS].id
                = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, Map::Buildings::BT_BARRACKS);
            DAT_BuildingsState.setupBarracksCampgroundPositions(playerID);
        }
        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_MERCENARYPOST) {
            this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_MERCENARYPOST].id
                = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(playerID, Map::Buildings::BT_MERCENARYPOST);
            DAT_BuildingsState.setupMercenaryPostCampgroundPositions(playerID);
        }
    }

}
}
