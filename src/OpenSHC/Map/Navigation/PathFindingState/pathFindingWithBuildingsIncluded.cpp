#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x00498400
        BOOLEnum PathFindingState::pathFindingWithBuildingsIncluded(
            uint x, uint y, uint x2, uint y2, int maxOptionsToTry, int zeroMeansResetAlgorithm)
        {
            bool const onMap = x <= MC_MAP_XY_LIMIT_MIN_1 && y <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] != 0;
            if (!onMap) {
                return FALSE;
            }
            if (x2 != -1) {
                bool const targetOnMap = x2 <= MC_MAP_XY_LIMIT_MIN_1 && y2 <= MC_MAP_XY_LIMIT_MIN_1
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y2 * MC_MAP_XY_LIMIT + x2] != 0;
                if (!targetOnMap) {
                    return FALSE;
                }
            }
            if (zeroMeansResetAlgorithm == 0) {
                ++this->searchGeneration;
                if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                    this->searchGeneration = 1;
                    MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                        sizeof(DAT_TileMapState::instance.WalkLayer), 0, &DAT_TileMapState::instance.WalkLayer[0]);
                }
                this->searchQueue.writeIndex = 1;
                this->searchQueue.readIndex = 0;
                this->searchQueue.currentDistance = 1;
            }
            ++this->DAT_Ass;
            this->searchQueue.yQueue[0] = y;
            this->searchQueue.xQueue[0] = x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            // assigned in each arm: a default of 0 and one if reads lower
            uint targetTile;
            if (x2 == -1) {
                targetTile = 0;
            } else {
                targetTile = DAT_ViewportRenderState::instance.translationMatrix[y2].addXgetTile + x2;
            }
            // a while: the read index steps and wraps at the end of the body
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile == targetTile) {
                    return TRUE;
                }
                if (this->searchQueue.readIndex >= maxOptionsToTry) {
                    return FALSE;
                }
                // one unsigned test for both bounds, as the original has it
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return FALSE;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > 400) {
                    return FALSE;
                }
                uint const _logic = DAT_TileMapState::instance.LogicLayer[_tile];
                // read after the LogicLayer entry: in this order the two loads come out as the original's
                int const _building = DAT_TileMapState::instance.BuildingLayer[_tile];
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    int const _candidate
                        = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState::instance.WalkLayer[_candidate] == this->searchGeneration) {
                        continue;
                    }
                    if ((DAT_TileMapState::instance.PathLinkageLayer[_tile]
                            & DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction])
                        == 0) {
                        // no linkage bit: only a straight step onto or off a wall, with no building on either tile
                        if ((_direction & 1) != 0) {
                            continue;
                        }
                        uint const _candidateLogic = DAT_TileMapState::instance.LogicLayer[_candidate];
                        if ((_candidateLogic
                                & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                    | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                    | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                    | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                    | LogicHelpers::L_MOAT))
                            != 0) {
                            continue;
                        }
                        if (_building != 0) {
                            continue;
                        }
                        if (DAT_TileMapState::instance.BuildingLayer[_candidate] != 0) {
                            continue;
                        }
                        if ((_logic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0
                            && (_candidateLogic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                            continue;
                        }
                        if ((_logic & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0
                            && (_candidateLogic & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0) {
                            continue;
                        }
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
            return FALSE;
        }

    }
}
}
