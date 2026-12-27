#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410B20
        // FUNCTION: STRONGHOLDCRUSADER 0x00410B10
        int BuildingsState::findClosestReachableAlliedBuilding(int unitID)
        {
            int closestBuildingID = 0;
            int closestDistance = 1000;
            int const fromArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState == 0
                    || this->buildings[buildingID].logicalState == BLS_REMOVE) {
                    continue;
                }
                if (DAT_GameState.mapAndTime.playerTeams[this->buildings[buildingID].owner]
                    != DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[unitID].owner]) {
                    continue;
                }
                if (this->buildings[buildingID].fireDuration == 0) {
                    continue;
                }
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[unitID].x,
                    DAT_UnitsState.units[unitID].y, this->buildings[buildingID].buildingEntryX,
                    this->buildings[buildingID].buildingEntryY);
                if (DAT_DirectionAlgorithmState.distanceHigh >= closestDistance) {
                    continue;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildings[buildingID].buildingEntryY].addXgetTile
                    + this->buildings[buildingID].buildingEntryX;
                if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                        DAT_UnitsState.units[unitID].owner, fromArea, DAT_TileMapState.PathConnectionLayer[tile], 0)
                    != 0) {
                    closestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    closestBuildingID = buildingID;
                }
            }
            if (closestBuildingID != 0) {
                return closestBuildingID;
            }
            return 0;
        }

    }
}
}
