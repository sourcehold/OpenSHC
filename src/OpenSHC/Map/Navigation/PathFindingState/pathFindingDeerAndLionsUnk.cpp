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

        // FUNCTION: STRONGHOLDCRUSADER 0x0049B1D0
        void PathFindingState::pathFindingDeerAndLionsUnk(int originArea, uint destinationX, uint destinationY)
        {
            if (destinationX > MC_MAP_XY_LIMIT_MIN_1 || destinationY > MC_MAP_XY_LIMIT_MIN_1) {
                return;
            }
            if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[destinationY * MC_MAP_XY_LIMIT + destinationX] == 0) {
                return;
            }
            this->climbX = destinationX;
            this->climbY = destinationY;
            ++this->calculations;
            ++this->searchGeneration;
            if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, &DAT_TileMapState.WalkLayer[0]);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.xQueue[0] = destinationX;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = destinationY;
            this->searchQueue.tilesQueue[0]
                = destinationX + DAT_ViewportRenderState.translationMatrix[destinationY].addXgetTile;
            DAT_TileMapState.CertainPathLayer[this->searchQueue.tilesQueue[0]] = this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            // a while: the read index steps and wraps at the end of the body
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                if (DAT_TileMapState.PathConnectionLayer[_tile] == originArea) {
                    this->climbX = _x;
                    this->climbY = _y;
                    return;
                }
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > 6) {
                    return;
                }
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    int const _candidate = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    if ((DAT_TileMapState.LogicLayer[_candidate]
                            & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                        != 0) {
                        continue;
                    }
                    DAT_TileMapState.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                    DAT_TileMapState.WalkLayer[_candidate] = this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset + _y;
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
        }

    }
}
}
