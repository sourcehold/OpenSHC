#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419D80
        // FUNCTION: STRONGHOLDCRUSADER 0x00419D70
        void BuildingsState::updateEnemyBuildings(int playerID)
        {
            DAT_GameState.mapAndTime.playerBuildingInfoIndex[playerID] = 0;
            if (DAT_GameSynchronyState.currentGameMode != 0
                && DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                && DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
                return;
            }
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0
                    && DAT_GameState.mapAndTime.playerTeams[this->buildings[buildingID].owner]
                        != DAT_GameState.mapAndTime.playerTeams[playerID]
                    && this->buildings[buildingID].logicalState != BLS_REMOVE) {
                    switch (this->buildings[buildingID].buildingType) {
                    case BT_STOCKPILE:
                    case BT_QUARRYSTOCKPILE:
                    case BT_RUINS:
                    case BT_MANORHOUSE:
                    case BT_STONEKEEP:
                    case BT_STRONGHOLD:
                    case BT_KEEPFOUR:
                    case BT_KEEPFIVE:
                    case BT_DRAWBRIDGE:
                    case BT_TUNNEL:
                    case BT_CAMPFIRE:
                    case BT_SIGNPOST:
                    case BT_PARADEGROUND:
                    case BT_FIREBALLISTA:
                    case BT_CAMPGROUND:
                    case BT_PARADEGROUND2:
                    case BT_PARADEGROUND3:
                    case BT_PARADEGROUND4:
                    case BT_PARADEGROUND5:
                    case BT_KILLINGPIT:
                    case BT_KEEPDOOR_LEFT:
                    case BT_KEEPDOOR_RIGHT:
                    case BT_KEEPDOOR:
                    case BT_CATAPULT:
                    case BT_TREBUCHET:
                    case BT_SIEGE_TOWER:
                    case BT_BATTERING_RAM:
                    case BT_SHIELD:
                    case BT_TUNNEL_CONSTRUCTION:
                    case BT_POND:
                        break;
                    default:
                        DAT_GameState.mapAndTime.playerEnemyBuildingIDs[playerID][DAT_GameState.mapAndTime
                                .playerBuildingInfoIndex[playerID]] = buildingID;
                        DAT_GameState.mapAndTime.playerEnemyBuildingUID[playerID][DAT_GameState.mapAndTime
                                .playerBuildingInfoIndex[playerID]] = this->buildings[buildingID].uid;
                        DAT_GameState.mapAndTime.playerBuildingInfoIndex[playerID] += 1;
                        break;
                    }
                }
            }
        }

    }
}
}
