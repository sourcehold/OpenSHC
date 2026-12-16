#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADER 0x0049A6D0
        void PathFindingState::raiseLand2(uint ySpace, uint y, int maxDistance)
        {
            if (ySpace > MC_MAP_XY_LIMIT_MIN_1 || y > MC_MAP_XY_LIMIT_MIN_1
                || DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + ySpace] == 0) {
                return;
            }
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TileMapState.CertainPathLayer), 0, (void*)(DAT_TileMapState.CertainPathLayer));
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = y;
            this->searchQueue.xQueue[0] = ySpace;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + ySpace;
            DAT_TileMapState.CertainPathLayer[this->searchQueue.tilesQueue[0]] = this->searchQueue.currentDistance;
            ushort _startArea = DAT_TileMapState.PathConnectionLayer[this->searchQueue.tilesQueue[0]];
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint tileUnk = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (MC_MAP_TILES_COUNT - 1 < tileUnk)
                    break;
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[tileUnk];
                if (this->searchQueue.currentDistance > maxDistance)
                    break;
                DAT_TileMapState.raiseLand(tileUnk, _y, 4, 1);
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    int _candidate = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + tileUnk;
                    if (DAT_TileMapState.CertainPathLayer[_candidate] <= 0
                        && (ushort)DAT_TileMapState.PathConnectionLayer[_candidate] == _startArea
                        && (DAT_TileMapState.LogicLayer[_candidate]
                               & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                            == 0) {
                        DAT_TileMapState.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset + _x;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset + _y;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _candidate;
                        this->searchQueue.writeIndex += 1;
                        if (MC_MAP_TILES_COUNT <= this->searchQueue.writeIndex) {
                            this->searchQueue.writeIndex = 0;
                        }
                    }
                }

                this->searchQueue.readIndex += 1;
                if (MC_MAP_TILES_COUNT <= this->searchQueue.readIndex) {
                    this->searchQueue.readIndex = 0;
                }
            }
            DAT_TileMapState.forceUpdateLogicalAndMiscDisplayLayers = TRUE;
            DAT_TileMapState.forceUpdateTextureTilemap = TRUE;
            DAT_TileMapState.forceUpdateGFXLayers = TRUE;
        }

    }
}
}
