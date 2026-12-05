#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Buildings::BT_TOWER1;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_FORD;
        using OpenSHC::Map::LogicHelpers::L_MOAT;
        using OpenSHC::Map::LogicHelpers::L_RIVER;
        using OpenSHC::Map::LogicHelpers::L_ROCKY;
        using OpenSHC::Map::LogicHelpers::L_SEA;
        using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
        using OpenSHC::Map::LogicHelpers::L_TREE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

        using OpenSHC::Map::Location::Point8ShortXY;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A4140
        bool PathFindingState::pathFindingToAttackCastleIncludingMoat(
            undefined4 playerID, int wallOwnerPlayerID, uint x, uint y, byte* out_successUnk, int* out_x, int* out_y)
        {
            this->calculations++;
            MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                0x27420, '\0', (void*)((int)(DAT_TileMapState::instance.CertainPathLayer)));
            *out_y = 0;
            *out_x = 0;
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return false;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == '\0') {
                return false;
            }
            this->searchGeneration++;
            if (32000 < this->searchGeneration) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    0x27420, '\0', (void*)((int)(DAT_TileMapState::instance.WalkLayer)));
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
                int _currentTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_currentTile < 0 || _currentTile >= MC_MAP_TILES_COUNT) {
                    return false;
                }
                int _currentX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _currentY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                if ((DAT_TileMapState::instance.LogicLayer[_currentTile] & L_WALL_OR_GATEHOUSE) != 0
                    && (DAT_TileMapState::instance.LogicLayer[_currentTile] & L_STOCKPILEUnk) == 0
                    && wallOwnerPlayerID
                        == (DAT_TileMapState::instance.WallOwnerLayer[_currentTile] & WO_OWNER_MASK) + 1) {
                    *out_successUnk = 1;
                    *out_x = _currentX;
                    *out_y = _currentY;
                    return true;
                }
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_currentTile];
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int _nextTile
                        = DAT_TileMapState::instance.directionTranslationMatrix[_currentY][_direction] + _currentTile;
                    uint const _logic = DAT_TileMapState::instance.LogicLayer[_nextTile];
                    if (DAT_TileMapState::instance.WalkLayer[_nextTile] == this->searchGeneration
                        || (_logic & (L_SEA | L_BORDER | L_BORDER_EDGE)) != 0
                        || (((_logic & L_RIVER) != 0) && ((_logic & L_FORD) == 0)) || (_logic & L_ROCKY) != 0
                        || (_logic & L_TREE) != 0) {
                        continue;
                    }
                    if (DAT_TileMapState::instance.BuildingLayer[_nextTile] != 0
                        && 2U < DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[_nextTile]]
                                    .buildingType
                                - 74U) {
                        continue;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[_nextTile] & L_MOAT) != 0) {
                        int _moatID = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::returnMoatIDForPlayerIDs,
                            DAT_TileMapState::ptr)(_nextTile, wallOwnerPlayerID);
                        if (_moatID != 0) {
                            *out_successUnk = 0;
                            int const _nextY
                                = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_nextTile];
                            *out_y = _nextY;
                            *out_x
                                = _nextTile - DAT_ViewportRenderState::instance.translationMatrix[_nextY].addXgetTile;
                            return true;
                        }
                        continue;
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_nextTile]
                        = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_nextTile] = (short)this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                        + _currentX;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + _currentY;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _nextTile;
                    this->searchQueue.writeIndex++;
                    if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.writeIndex = 0;
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return false;
        }

    }
}
}
