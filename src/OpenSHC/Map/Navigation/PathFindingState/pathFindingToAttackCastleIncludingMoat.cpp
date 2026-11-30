#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A4140
        bool PathFindingState::pathFindingToAttackCastleIncludingMoat(
            undefined4 playerID, int wallOwnerPlayerID, uint x, uint y, byte* out_reachedWall, int* out_x, int* out_y)
        {
            ++this->calculations;
            MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                sizeof(DAT_TileMapState::instance.CertainPathLayer), 0,
                &DAT_TileMapState::instance.CertainPathLayer[0]);
            *out_y = 0;
            *out_x = 0;
            if (x > MC_MAP_XY_LIMIT_MIN_1 || y > MC_MAP_XY_LIMIT_MIN_1) {
                return false;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return false;
            }
            ++this->searchGeneration;
            if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, &DAT_TileMapState::instance.WalkLayer[0]);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = y;
            this->searchQueue.xQueue[0] = x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            // the distance read back from the field, as the original does: a plain 1 reads lower
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            // a while: the read index steps and wraps at the end of the body
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return false;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return false;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                if ((DAT_TileMapState::instance.LogicLayer[_tile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0
                    && (DAT_TileMapState::instance.LogicLayer[_tile] & LogicHelpers::L_STOCKPILEUnk) == 0
                    && wallOwnerPlayerID == (DAT_TileMapState::instance.WallOwnerLayer[_tile] & 7) + 1) {
                    *out_reachedWall = 1;
                    *out_x = _x;
                    *out_y = _y;
                    return true;
                }
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                // the four straight directions only
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; _direction += 2) {
                    int const _candidate
                        = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    uint const _logic = DAT_TileMapState::instance.LogicLayer[_candidate];
                    if (DAT_TileMapState::instance.WalkLayer[_candidate] == this->searchGeneration) {
                        continue;
                    }
                    if ((_logic & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE)) != 0) {
                        continue;
                    }
                    if ((_logic & LogicHelpers::L_RIVER) != 0 && (_logic & LogicHelpers::L_FORD) == 0) {
                        continue;
                    }
                    if ((_logic & LogicHelpers::L_ROCKY) != 0) {
                        continue;
                    }
                    if ((_logic & LogicHelpers::L_TREE) != 0) {
                        continue;
                    }
                    if (DAT_TileMapState::instance.BuildingLayer[_candidate] != 0) {
                        int const _type = DAT_BuildingsState::instance
                                              .buildings[DAT_TileMapState::instance.BuildingLayer[_candidate]]
                                              .buildingType;
                        // the range as a flag: in the if itself the compiler compares each bound
                        bool const _isTower = _type >= Buildings::BT_TOWER1 && _type <= Buildings::BT_TOWER3;
                        if (!_isTower) {
                            continue;
                        }
                    }
                    if ((_logic & LogicHelpers::L_MOAT) != 0) {
                        if (MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::returnMoatIDForPlayerIDs,
                                DAT_TileMapState::ptr)(_candidate, wallOwnerPlayerID)
                            != 0) {
                            *out_reachedWall = 0;
                            int const _moatY
                                = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_candidate];
                            *out_y = _moatY;
                            *out_x
                                = _candidate - DAT_ViewportRenderState::instance.translationMatrix[_moatY].addXgetTile;
                            return true;
                        }
                        continue;
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_candidate] = this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                        + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _candidate;
                    ++this->searchQueue.writeIndex;
                    if (MC_MAP_TILES_COUNT <= this->searchQueue.writeIndex) {
                        this->searchQueue.writeIndex = 0;
                    }
                }
                ++this->searchQueue.readIndex;
                if (MC_MAP_TILES_COUNT <= this->searchQueue.readIndex) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return false;
        }

    }
}
}
