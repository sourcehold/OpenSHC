#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    using Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045C280
    // FUNCTION: STRONGHOLDCRUSADER 0x0045C050
    void GameStateStructures::spawnPoisonCloudsAtRandomStorageOrArmyBuilding(int playerID, int count)
    {
        int targetCount = 0;
        if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id <= 0) {
            return;
        }
        this->spawnPoisonCloudsAroundBuilding(
            this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id);
        for (int buildingID = 1; buildingID < DAT_BuildingsState.maxBuildingsCount; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && DAT_BuildingsState.buildings[buildingID].logicalState != Map::Buildings::BLS_REMOVE
                && DAT_BuildingsState.buildings[buildingID].owner == playerID) {
                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case Map::Buildings::BT_MERCENARYPOST:
                case Map::Buildings::BT_BARRACKS:
                case Map::Buildings::BT_STOCKPILE:
                case Map::Buildings::BT_ARMORY:
                case Map::Buildings::BT_GRANARY:
                case Map::Buildings::BT_ENGINEERSGUILD:
                case Map::Buildings::BT_TUNNELERSGUILD:
                    ++targetCount;
                }
            }
        }
        if (targetCount == 0) {
            return;
        }
        for (; count > 0; count = count - 1) {
            int targetsToSkip = (int)SEC_RNG.currentNumber2 % targetCount;
            SEC_RNG.nextRandomNumber2();
            for (int buildingID = 1; buildingID < DAT_BuildingsState.maxBuildingsCount; ++buildingID) {
                if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                    && DAT_BuildingsState.buildings[buildingID].logicalState != Map::Buildings::BLS_REMOVE
                    && DAT_BuildingsState.buildings[buildingID].owner == playerID) {
                    switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                    case Map::Buildings::BT_MERCENARYPOST:
                    case Map::Buildings::BT_BARRACKS:
                    case Map::Buildings::BT_STOCKPILE:
                    case Map::Buildings::BT_ARMORY:
                    case Map::Buildings::BT_GRANARY:
                    case Map::Buildings::BT_ENGINEERSGUILD:
                    case Map::Buildings::BT_TUNNELERSGUILD:
                        --targetsToSkip;
                        if (targetsToSkip < 0) {
                            this->spawnPoisonCloudsAroundBuilding(buildingID);
                            buildingID = 2000;
                        }
                    }
                }
            }
        }
    }

}
}
