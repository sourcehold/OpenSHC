#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040ADC0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040ADB0
        int BuildingsState::findNextReachableDefensiveBuildingForPlayer(
            int playerID, int buildingXPosition, int buildingYPosition, int buildingID)
        {
            int const fromArea
                = (short)DAT_TileMapState
                      .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[buildingYPosition].addXgetTile
                          + buildingXPosition];
            for (int i = 0; i < this->maxBuildingsCount; ++i) {
                ++buildingID;
                if (buildingID >= this->maxBuildingsCount) {
                    buildingID = 1;
                }
                if (this->buildings[buildingID].logicalState == 0
                    || this->buildings[buildingID].logicalState == BLS_REMOVE
                    || this->buildings[buildingID].owner != playerID) {
                    continue;
                }
                if (this->buildings[buildingID].buildingType != BT_TOWER1
                    && this->buildings[buildingID].buildingType != BT_TOWER2
                    && this->buildings[buildingID].buildingType != BT_TOWER3
                    && this->buildings[buildingID].buildingType != BT_TOWER4
                    && this->buildings[buildingID].buildingType != BT_TOWER5
                    && this->buildings[buildingID].buildingType != BT_MANORHOUSE
                    && this->buildings[buildingID].buildingType != BT_STONEKEEP
                    && this->buildings[buildingID].buildingType != BT_STRONGHOLD
                    && this->buildings[buildingID].buildingType != BT_KEEPFOUR
                    && this->buildings[buildingID].buildingType != BT_KEEPFIVE
                    && this->buildings[buildingID].buildingType != BT_GATEHOUSELARGE
                    && this->buildings[buildingID].buildingType != BT_GATEHOUSESMALL
                    && this->buildings[buildingID].buildingType != BT_SHRINE) {
                    continue;
                }
                if (this->buildings[buildingID].defensePointX == 0) {
                    continue;
                }
                int const toArea
                    = (short)DAT_TileMapState
                          .PathConnectionLayer[DAT_ViewportRenderState
                                                   .translationMatrix[this->buildings[buildingID].defensePointY]
                                                   .addXgetTile
                              + this->buildings[buildingID].defensePointX];
                if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                        this->buildings[buildingID].owner, fromArea, toArea, 0)
                    != 0) {
                    return buildingID;
                }
            }
            return 0;
        }

    }
}
}
