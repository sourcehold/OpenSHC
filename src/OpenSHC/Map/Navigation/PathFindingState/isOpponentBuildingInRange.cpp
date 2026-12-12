#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::Location::Point8ShortXY;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A9200
        BOOLEnum PathFindingState::isOpponentBuildingInRange(
            int playerID, int x, int y, int range, int param_5, int param_6, int keepRange)
        {
            if ((uint)x > MC_MAP_XY_LIMIT_INCLUSIVE || (uint)y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return FALSE;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return FALSE;
            }
            this->calculations++;
            this->searchGeneration++;
            if (this->searchGeneration > 32000) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    0x27420, 0, (void*)((int)(DAT_TileMapState::instance.WalkLayer)));
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = (short)y;
            this->searchQueue.xQueue[0] = (short)x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    break;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    break;
                }
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT
                    || this->searchQueue.currentDistance > range) {
                    break;
                }
                short _buildingID = DAT_TileMapState::instance.BuildingLayer[_tile];
                if (_buildingID != 0
                    && DAT_BuildingDefinedData::instance.BuildingTypeOwnable
                            [(short)DAT_BuildingsState::instance.buildings[_buildingID].buildingType]
                        != 0
                    && DAT_GameState::instance.mapAndTime
                            .playerTeams[DAT_BuildingsState::instance.buildings[_buildingID].owner]
                        != DAT_GameState::instance.mapAndTime.playerTeams[playerID]) {
                    return TRUE;
                }
                // an enemy wall, tower or gatehouse
                if ((DAT_TileMapState::instance.LogicLayer[_tile] & L_WALL_OR_GATEHOUSE) != 0
                    && (DAT_TileMapState::instance.LogicLayer[_tile] & L_STOCKPILEUnk) == 0
                    && DAT_GameState::instance.mapAndTime
                            .playerTeams[(DAT_TileMapState::instance.WallOwnerLayer[_tile] & WO_OWNER_MASK) + 1]
                        != DAT_GameState::instance.mapAndTime.playerTeams[playerID]) {
                    return TRUE;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int _newTile = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState::instance.WalkLayer[_newTile] != this->searchGeneration
                        && (DAT_TileMapState::instance.LogicLayer[_newTile] & (L_BORDER | L_BORDER_EDGE)) == 0) {
                        DAT_TileMapState::instance.CertainPathLayer[_newTile]
                            = (short)this->searchQueue.currentDistance + 1;
                        DAT_TileMapState::instance.WalkLayer[_newTile] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.xOffset
                            + _x;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.yOffset
                            + _y;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _newTile;
                        this->searchQueue.writeIndex++;
                        if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                            this->searchQueue.writeIndex = 0;
                        }
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            if (keepRange != -1
                && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::isTileInRangeOfKeepRange, this)(
                       playerID, x, y, keepRange)
                    != 0) {
                return TRUE;
            }
            return FALSE;
        }

    }
}
}
