#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410450
        // FUNCTION: STRONGHOLDCRUSADER 0x00410440
        BOOLEnum BuildingsState::canUnitReachBuildingPerimeter(int buildingID, int unitID)
        {
            if (buildingID == 0 || buildingID >= 2000) {
                return FALSE;
            }
            int const unitArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            int const size = this->buildings[buildingID].widthOrHeight;
            int const buildingHeight
                = DAT_TileMapState
                      .DefaultHeightLayer[DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted];
            int const tileCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[size];
            BOOLEnum onlyAssassins = FALSE;
            if (DAT_UnitsState.selectionContainsOnlyArabAssassins()) {
                onlyAssassins = TRUE;
            }
            for (int i = 0; i < tileCount; ++i) {
                this->computePerimeterTileOffset(size, 1, i, 0);
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[this->buildings[buildingID].y + this->DAT_TempYOffset]
                          .addXgetTile
                    + this->buildings[buildingID].x + this->DAT_TempXOffset;
                int const area = DAT_TileMapState.PathConnectionLayer[tile];
                int tileHeight = DAT_TileMapState.HeightLayer[tile];
                if (DAT_TileMapState.BuildingLayer[tile] != 0) {
                    tileHeight
                        += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[tile]);
                }
                if (abs(buildingHeight - tileHeight) >= 16 || area == 0) {
                    continue;
                }
                int reachable;
                if (onlyAssassins == TRUE) {
                    reachable = DAT_PathFindingState.calculateCanReachUsingCachedAreaLogic(
                        DAT_UnitsState.units[unitID].tile, tile);
                } else {
                    reachable = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                        DAT_UnitsState.units[unitID].owner, unitArea, area, DAT_UnitsState.canAUnitClimb());
                }
                if (reachable != 0) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
