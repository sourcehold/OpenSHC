#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;

        // FUNCTION: STRONGHOLDCRUSADER 0x0049FC00
        dword PathFindingState::pathFindingRelated(int maxDistance, uint x, uint y, int costMapIndex)
        {
            int _bestCost = 1000;
            dword _bestTile = 0;
            int _bestDistance = 10000;
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return 1000;
            }
            if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return 1000;
            }
            this->calculations++;
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = (short)y;
            this->searchQueue.xQueue[0] = (short)x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            int const _startCost
                = DAT_TileMapState.SEC_PathfindingCostTileMap1105[costMapIndex][this->searchQueue.tilesQueue[0]];
            DAT_TileMapState.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT
                    || this->searchQueue.currentDistance > maxDistance) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    if ((DAT_TileMapState.PathLinkageLayer[_tile]
                            & DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[_direction])
                        == 0) {
                        continue;
                    }
                    dword const _next = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState.WalkLayer[_next] == this->searchGeneration) {
                        continue;
                    }
                    // costs below 4 count as 0; take a cheaper cost, or the same cost when it is nearer
                    int _cost = DAT_TileMapState.SEC_PathfindingCostTileMap1105[costMapIndex][_next];
                    if (_cost <= 3) {
                        _cost = 0;
                    }
                    if (_cost != 0 && _cost < _bestCost) {
                        _bestCost = _cost;
                        _bestDistance = DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(x, y,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset + _x,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset + _y);
                        _bestTile = _next;
                    } else if (_cost == _bestCost) {
                        int const _distance = DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(x, y,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset + _x,
                            DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset + _y);
                        if (_distance < _bestDistance) {
                            _bestCost = _cost;
                            _bestDistance = _distance;
                            _bestTile = _next;
                        }
                    }
                    DAT_TileMapState.CertainPathLayer[_next] = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState.WalkLayer[_next] = (short)this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _next;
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
            this->field_0x9c = _startCost - _bestCost;
            return _bestTile;
        }

    }
}
}
