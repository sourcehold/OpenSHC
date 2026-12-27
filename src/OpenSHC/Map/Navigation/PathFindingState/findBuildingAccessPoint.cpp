#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        /*
          Finds where a unit should stand to work on a building. Every perimeter tile of the building whose height is
          within 32 of the building's foundation and within 16 of its terrain height, and that the unit's area can
          reach, is a candidate; the one closest to the unit wins. pResultTile receives the building tile next to
          it. Returns the access tile, or 0 if there is none.
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A89D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A8860
        int PathFindingState::findBuildingAccessPoint(int unitID, int buildingID, int* pResultTile)
        {
            int const buildingX = DAT_BuildingsState.buildings[buildingID].x;
            int const buildingY = DAT_BuildingsState.buildings[buildingID].y;
            int validCount = 0;
            uint const buildingSize = DAT_BuildingsState.buildings[buildingID].widthOrHeight;
            int const foundationHeight
                = DAT_TileMapState
                      .DefaultHeightLayer[DAT_BuildingsState.buildings[buildingID].currentTilePositionAdjusted];
            int const unitArea = (short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            int const unitOwner = DAT_UnitsState.units[unitID].owner;
            int const accessibleTilesCount = DAT_BuildingDefinedData.BuildingAccessibleTilesCount[buildingSize];
            int accessibleIndex = 0;
            // pairs of access tile and the building tile next to it
            int accessPoints[200][2];
            for (int n = 0; n < accessibleTilesCount; ++n) {
                DAT_BuildingsState.setupBuildingEntrancesOffset(buildingSize, 1, accessibleIndex, 0);
                int const accessTile
                    = DAT_ViewportRenderState.translationMatrix[buildingY + DAT_BuildingsState.DAT_TempYOffset]
                          .addXgetTile
                    + DAT_BuildingsState.DAT_TempXOffset + buildingX;
                int const height = DAT_TileMapState.HeightLayer[accessTile];
                if (abs(foundationHeight - height) < 32
                    && ((short)DAT_TileMapState.PathConnectionLayer[accessTile] == unitArea
                        || DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                               unitOwner, unitArea, (short)DAT_TileMapState.PathConnectionLayer[accessTile], 0)
                            != 0)
                    && abs(DAT_BuildingsState.buildings[buildingID].terrainHeight - height) < 16) {
                    accessPoints[validCount][0] = accessTile;
                    accessPoints[validCount][1] = 0;
                    for (int i = 0; i < 4; ++i) {
                        int const buildingTile
                            = DAT_ViewportRenderState
                                  .translationMatrix[buildingY + DAT_BuildingsState.DAT_TempYOffset
                                      + DAT_ClimbLogicDefinedData.CardinalHorizontalFirstSearchOrder[i].y]
                                  .addXgetTile
                            + buildingX + DAT_BuildingsState.DAT_TempXOffset
                            + DAT_ClimbLogicDefinedData.CardinalHorizontalFirstSearchOrder[i].x;
                        if (DAT_TileMapState.BuildingLayer[buildingTile] == buildingID) {
                            accessPoints[validCount][1] = buildingTile;
                            break;
                        }
                    }
                    validCount++;
                }
                accessibleIndex++;
                if (accessibleIndex >= accessibleTilesCount) {
                    accessibleIndex = 0;
                }
            }
            int closest = -1;
            *pResultTile = 0;
            int closestDistance = 10000;
            for (int i = 0; i < validCount; ++i) {
                int const accessTile = accessPoints[i][0];
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[accessTile];
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[unitID].x,
                    DAT_UnitsState.units[unitID].y,
                    accessTile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile, y);
                if (DAT_DirectionAlgorithmState.distanceHigh < closestDistance) {
                    closestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    closest = i;
                }
            }
            if (closest == -1) {
                return 0;
            }
            *pResultTile = accessPoints[closest][1];
            return accessPoints[closest][0];
        }

    }
}
}
