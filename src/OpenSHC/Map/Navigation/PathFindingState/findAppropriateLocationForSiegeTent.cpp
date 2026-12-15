#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x0049F7D0
        dword PathFindingState::findAppropriateLocationForSiegeTent(
            int distanceUnk, uint x, uint y, undefined4 selectionID, uint requiredDistanceFromAIZone, int playerID)
        {
            bool const onMap = x <= MC_MAP_XY_LIMIT_MIN_1 && y <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] != 0;
            if (!onMap) {
                return 0;
            }
            ++this->calculations;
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
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            // the distance read back from the field, as the original does: a plain 1 reads lower
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            // a while: the read index steps and wraps at the end of the body
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return 0;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return 0;
                }
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (MC_MAP_TILES_COUNT < this->searchQueue.currentDistance) {
                    return 0;
                }
                if (this->searchQueue.currentDistance > distanceUnk) {
                    return 0;
                }
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    if ((DAT_TileMapState::instance.PathLinkageLayer[_tile]
                            & DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction])
                        == 0) {
                        continue;
                    }
                    int const _candidate
                        = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState::instance.WalkLayer[_candidate] == this->searchGeneration) {
                        continue;
                    }
                    BOOLEnum _zoneDistanceMatches = TRUE;
                    if (requiredDistanceFromAIZone != 0) {
                        int const _plane = DAT_TroopValueState::instance.attackInfo.playerInfo[playerID - 1]
                                               .currentPlayerID_OR_attackedPlayerID_OR_one;
                        if (DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[_plane][_candidate]
                            != requiredDistanceFromAIZone) {
                            _zoneDistanceMatches = FALSE;
                        }
                    }
                    // a tent goes at least five steps out from the start
                    if (this->searchQueue.currentDistance > 4 && DAT_TileMapState::instance.UnitLayer[_candidate] == 0
                        && _zoneDistanceMatches) {
                        int _maxHeight = DAT_TileMapState::instance.HeightLayer[_candidate];
                        int _minHeight = _maxHeight;
                        int const _candidateY
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .int_.yOffset
                            + _y;
                        int _freeNeighbours = 0;
                        // a tent needs the eight tiles around it free, and their heights less than 12 apart
                        for (int _aroundDirection = 0; _aroundDirection < Enums::PFC_DIRECTIONS; ++_aroundDirection) {
                            int const _neighbour
                                = DAT_TileMapState::instance.directionTranslationMatrix[_candidateY][_aroundDirection]
                                + _candidate;
                            uint const _neighbourLogic = DAT_TileMapState::instance.LogicLayer[_neighbour];
                            if ((_neighbourLogic
                                    & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                        | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                        | LogicHelpers::L_RIVER | LogicHelpers::L_FORD
                                        | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_FARM_FIELD_HOP
                                        | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT))
                                != 0) {
                                break;
                            }
                            if ((_neighbourLogic & LogicHelpers::L_PLAIN1_AND_FARM) != 0) {
                                break;
                            }
                            if (DAT_TileMapState::instance.UnitLayer[_neighbour] != 0) {
                                break;
                            }
                            if (DAT_TileMapState::instance.BuildingLayer[_neighbour] != 0) {
                                break;
                            }
                            int const _height = DAT_TileMapState::instance.HeightLayer[_neighbour];
                            if (_height > _maxHeight) {
                                _maxHeight = _height;
                            } else if (_height < _minHeight) {
                                _minHeight = _height;
                            }
                            ++_freeNeighbours;
                        }
                        if (_freeNeighbours == Enums::PFC_DIRECTIONS && _maxHeight - _minHeight < 12) {
                            return _candidate;
                        }
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_candidate] = this->searchGeneration;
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
            return 0;
        }

    }
}
}
