#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8IntXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

        /*
          BFS from unit unitID's current tile, expanding within its own PathConnectionLayer area or   through
          walls/structures. When a tile in a different area is encountered, checks whether that   area connects to the
          target area (targetX, targetY) via   calculateCanPlayerUnitsNavigateToAreaFromArea. Selects the neighbour tile
          with the minimum   Chebyshev distance to the target. Stores the source tile in ALG_TargetTile and the bridge
          tile in   ALG_ResultTile. Returns 1 on success, 0 if no bridge found.      renamed by: Claude Sonnet 4.6
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A6AB0
        BOOLEnum PathFindingState::findCrossAreaBridgeTileToTarget(int unitID, uint targetX, uint targetY)
        {
            uint _bestTile = 0;
            int _bestBridgeTile = 0;
            int _bestDistance = 10000;
            if (targetX > MC_MAP_XY_LIMIT_INCLUSIVE || targetY > MC_MAP_XY_LIMIT_INCLUSIVE
                || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[targetY * MC_MAP_XY_LIMIT + targetX]
                    == 0) {
                return FALSE;
            }
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.readIndex = 0;
            int const _unitArea
                = (short)DAT_TileMapState::instance.PathConnectionLayer[DAT_UnitsState::instance.units[unitID].tile];
            int const _targetArea
                = (short)DAT_TileMapState::instance
                      .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[targetY].addXgetTile
                          + targetX];
            this->searchQueue.yQueue[0] = DAT_UnitsState::instance.units[unitID].y;
            this->searchQueue.xQueue[0] = DAT_UnitsState::instance.units[unitID].x;
            this->searchQueue.tilesQueue[0] = DAT_UnitsState::instance.units[unitID].tile;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int const _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    uint const _logic = DAT_TileMapState::instance.LogicLayer[_next];
                    if (DAT_TileMapState::instance.WalkLayer[_next] == this->searchGeneration
                        || (_logic & L_CRENEL_VARIATIONUnk) != 0) {
                        continue;
                    }
                    // walk the unit's own area and its walls and keep
                    if ((short)DAT_TileMapState::instance.PathConnectionLayer[_next] == _unitArea
                        || (_logic & (L_WALL_OR_GATEHOUSE | L_KEEP_NON_MANOR_HOUSE)) != 0) {
                        DAT_TileMapState::instance.CertainPathLayer[_next]
                            = (short)this->searchQueue.currentDistance + 1;
                        DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = (short)DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .int_.xOffset
                            + _x;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = (short)DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .int_.yOffset
                            + _y;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _next;
                        this->searchQueue.writeIndex++;
                        if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                            this->searchQueue.writeIndex = 0;
                        }
                    }
                    // a neighbouring area from which the target is reachable: keep the one closest to the target
                    else if (MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                   calculateCanPlayerUnitsNavigateToAreaFromArea,
                                 DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[unitID].owner,
                                 (short)DAT_TileMapState::instance.PathConnectionLayer[_next], _targetArea,
                                 DAT_UnitsState::instance.units[unitID].unitCanClimb)
                        != 0) {
                        int const _distanceY = abs(
                            DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset
                            - targetY + _y);
                        int _distance = abs(
                            DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset
                            - targetX + _x);
                        if (_distance <= _distanceY) {
                            _distance = _distanceY;
                        }
                        if (_distance < _bestDistance) {
                            _bestDistance = _distance;
                            _bestTile = _tile;
                            _bestBridgeTile = _next;
                        }
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            if (_bestDistance < 10000) {
                this->ALG_TargetTile = _bestTile;
                this->ALG_ResultTile = _bestBridgeTile;
                return TRUE;
            }
            return FALSE;
        }

    }
}
}
