#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x0049AAD0
        void PathFindingState::updateWalkAndPathLayer(int param_1, uint xPosition, uint yPosition)
        {
            if (xPosition > MC_MAP_XY_LIMIT_MIN_1 || yPosition > MC_MAP_XY_LIMIT_MIN_1) {
                return;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[yPosition * MC_MAP_XY_LIMIT + xPosition]
                == 0) {
                return;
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
            this->searchQueue.yQueue[0] = yPosition;
            this->searchQueue.xQueue[0] = xPosition;
            this->searchQueue.tilesQueue[0]
                = DAT_ViewportRenderState::instance.translationMatrix[yPosition].addXgetTile + xPosition;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            // a while: the read index steps and wraps at the end of the body
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                // one unsigned test for both bounds, as the original has it
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                if (_y < this->mappingYRelated) {
                    this->mappingYRelated = _y;
                }
                if (_y > this->yLimit) {
                    this->yLimit = _y;
                }
                int const _column = _x / 10;
                int const _row = _y / 10;
                DAT_TileMapState::instance.mapping40x40[_row][_column] = 2;
                if (_column < DAT_TileMapState::instance.someYLike) {
                    DAT_TileMapState::instance.someYLike = _column;
                }
                if (_column > DAT_TileMapState::instance.someYLikeLimit) {
                    DAT_TileMapState::instance.someYLikeLimit = _column;
                }
                if (_row < DAT_TileMapState::instance.someIndex) {
                    DAT_TileMapState::instance.someIndex = _row;
                }
                if (_row > DAT_TileMapState::instance.someLimit) {
                    DAT_TileMapState::instance.someLimit = _row;
                }
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > param_1) {
                    break;
                }
                DAT_TileMapState::instance.ChangedLayer[_tile] = 2;
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    int const _candidate
                        = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState::instance.WalkLayer[_candidate] == this->searchGeneration) {
                        continue;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[_candidate]
                            & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                        != 0) {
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
            DAT_TileMapState::instance.forceUpdateLogicalAndMiscDisplayLayers = TRUE;
            DAT_TileMapState::instance.forceUpdateTextureTilemap = TRUE;
            DAT_TileMapState::instance.forceUpdateGFXLayers = TRUE;
        }

    }
}
}
