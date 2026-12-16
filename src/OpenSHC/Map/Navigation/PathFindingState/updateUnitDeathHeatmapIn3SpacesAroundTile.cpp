#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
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

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;

        // FUNCTION: STRONGHOLDCRUSADER 0x0049E0D0
        void PathFindingState::updateUnitDeathHeatmapIn3SpacesAroundTile(uint x, uint y)
        {
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return;
            }
            if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return;
            }
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = y;
            this->searchQueue.xQueue[0] = x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            DAT_TileMapState.CertainPathLayer[this->searchQueue.tilesQueue[0]] = this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return;
                }
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                int _distance = DAT_TileMapState.CertainPathLayer[_tile];
                if (_distance > MC_MAP_TILES_COUNT) {
                    this->searchQueue.currentDistance = _distance;
                    return;
                }
                if (_distance > 3) {
                    this->searchQueue.currentDistance = _distance;
                    return;
                }
                this->searchQueue.currentDistance = _distance;
                if (DAT_TileMapState.unitDeathHeatMap[_tile] < 250) {
                    DAT_TileMapState.unitDeathHeatMap[_tile]
                        = DAT_TileMapState.unitDeathHeatMap[_tile] - this->searchQueue.currentDistance + 4;
                }
                // queue the tiles reachable in each linked direction
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; ++_direction) {
                    if ((DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[_direction]
                            & DAT_TileMapState.PathLinkageLayer[_tile])
                        == 0) {
                        continue;
                    }
                    int const _candidate = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState.WalkLayer[_candidate] == this->searchGeneration) {
                        continue;
                    }
                    DAT_TileMapState.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                    DAT_TileMapState.WalkLayer[_candidate] = this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _candidate;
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
        }

    }
}
}
