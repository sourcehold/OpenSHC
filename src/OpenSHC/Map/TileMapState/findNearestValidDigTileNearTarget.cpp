#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00500980
    BOOLEnum TileMapState::findNearestValidDigTileNearTarget(int x1, int y1, int x2, int y2)
    {
        if (x1 < 0 || x1 > MC_MAP_XY_LIMIT_INCLUSIVE || y1 < 0 || y1 > MC_MAP_XY_LIMIT_INCLUSIVE) {
            return FALSE;
        }
        if (!DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y1 * MC_MAP_XY_LIMIT + x1]) {
            return FALSE;
        }
        if (x2 < 0 || x2 > MC_MAP_XY_LIMIT_INCLUSIVE || y2 < 0 || y2 > MC_MAP_XY_LIMIT_INCLUSIVE
            || !DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y2 * MC_MAP_XY_LIMIT + x2]) {
            return FALSE;
        }

        int area = this->PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[y1].addXgetTile + x1];
        int targetTile = DAT_ViewportRenderState.translationMatrix[y2].addXgetTile + x2;
        int bestDistance = 10000;
        int bestIndex = -1;
        int targetHeight = this->HeightLayer[targetTile];
        int targetBuildingID = this->BuildingLayer[targetTile];
        if (targetBuildingID != 0) {
            targetHeight += DAT_BuildingsState.getBuildingHeightForBuildingID(targetBuildingID);
        }

        for (int index = 0; index < countof(DAT_TerrainDefinedData.twoTileAxisOffsets); index++) {
            int fromXPosition = DAT_TerrainDefinedData.twoTileAxisOffsets[index].x + x2;
            int fromYPosition = DAT_TerrainDefinedData.twoTileAxisOffsets[index].y + y2;
            int tile = DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile + fromXPosition;
            if (this->PathConnectionLayer[tile] != area) {
                continue;
            }
            int height = this->HeightLayer[tile];
            int buildingID = this->BuildingLayer[tile];
            if (buildingID != 0) {
                height += DAT_BuildingsState.getBuildingHeightForBuildingID(buildingID);
            }
            if (height >= targetHeight + 16 || height <= targetHeight - 16) {
                continue;
            }
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(x1, y1, fromXPosition, fromYPosition);
            if (DAT_DirectionAlgorithmState.distanceHigh < bestDistance) {
                bestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                bestIndex = index;
            }
        }

        if (bestIndex <= -1) {
            this->destinationNearTargetX = x2;
            this->destinationNearTargetY = y2;
            return FALSE;
        }
        this->destinationNearTargetX = DAT_TerrainDefinedData.twoTileAxisOffsets[bestIndex].x + x2;
        this->destinationNearTargetY = DAT_TerrainDefinedData.twoTileAxisOffsets[bestIndex].y + y2;
        return TRUE;
    }

}
}
