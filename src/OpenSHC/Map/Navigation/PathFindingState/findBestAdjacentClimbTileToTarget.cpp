#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A5DA0
        undefined4 PathFindingState::findBestAdjacentClimbTileToTarget(
            int param_1, uint param_2, uint param_3, uint param_4, uint param_5)
        {
            bool const startOnMap = param_2 <= MC_MAP_XY_LIMIT_MIN_1 && param_3 <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[param_3 * MC_MAP_XY_LIMIT + param_2] != 0;
            if (!startOnMap) {
                return FALSE;
            }
            bool const targetOnMap = param_4 <= MC_MAP_XY_LIMIT_MIN_1 && param_5 <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[param_5 * MC_MAP_XY_LIMIT + param_4] != 0;
            if (!targetOnMap) {
                return FALSE;
            }
            BOOLEnum found = FALSE;
            int closestDistance = 1000;
            int const targetTile = DAT_ViewportRenderState::instance.translationMatrix[param_5].addXgetTile + param_4;
            int const startArea
                = DAT_TileMapState::instance
                      .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[param_3].addXgetTile
                          + param_2];
            int targetHeight = DAT_TileMapState::instance.HeightLayer[targetTile];
            if (DAT_TileMapState::instance.BuildingLayer[targetTile] != 0) {
                targetHeight
                    += MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                        DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[targetTile]);
            }
            for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                int const _neighbour
                    = DAT_TileMapState::instance.directionTranslationMatrix[param_5][_direction] + targetTile;
                if (MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                        this)(param_1, startArea, DAT_TileMapState::instance.PathConnectionLayer[_neighbour], 0)
                    == 0) {
                    continue;
                }
                int _height = DAT_TileMapState::instance.HeightLayer[_neighbour];
                if (DAT_TileMapState::instance.BuildingLayer[_neighbour] != 0) {
                    _height += MACRO_CALL_MEMBER(
                        OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                        DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[_neighbour]);
                }
                if (targetHeight > _height + 16 || targetHeight < _height - 16) {
                    continue;
                }
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                    DAT_DirectionAlgorithmState::ptr)(param_2, param_3,
                    DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset
                        + param_4,
                    DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset
                        + param_5);
                if (DAT_DirectionAlgorithmState::instance.distanceHigh < closestDistance) {
                    closestDistance = DAT_DirectionAlgorithmState::instance.distanceHigh;
                    this->climbX
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset
                        + param_4;
                    this->climbY
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset
                        + param_5;
                    found = TRUE;
                }
            }
            return found;
        }

    }
}
}
