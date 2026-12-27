#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049D9F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0049D880
        BOOLEnum PathFindingState::findClosestFreeTileNearUnitOnBuilding(
            int buildingID, int unitID, int x, int y, int* pX, int* pY)
        {
            this->searchGeneration++;
            this->calculations++;
            int _lowestDist = 10000;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            int _unitArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            *pX = DAT_UnitsState.units[unitID].x;
            *pY = DAT_UnitsState.units[unitID].y;
            this->searchQueue.yQueue[0] = DAT_UnitsState.units[unitID].y;
            this->searchQueue.xQueue[0] = DAT_UnitsState.units[unitID].x;
            int _startTile = DAT_UnitsState.units[unitID].tile;
            this->searchQueue.tilesQueue[0] = _startTile;
            DAT_TileMapState.CertainPathLayer[_startTile] = this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                // Chebyshev distance to (x, y)
                int _distX = abs(_x - x);
                int _distance = abs(_y - y);
                if (_distX > _distance) {
                    _distance = _distX;
                }
                if (_distance < _lowestDist) {
                    *pX = _x;
                    *pY = _y;
                    _lowestDist = _distance;
                }
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int _candidate = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    // queue free tiles of the same building in the unit's area
                    if (DAT_TileMapState.WalkLayer[_candidate] != this->searchGeneration
                        && DAT_TileMapState.PathConnectionLayer[_candidate] == _unitArea
                        && DAT_TileMapState.BuildingLayer[_candidate] == buildingID
                        && DAT_TileMapState.UnitLayer[_candidate] == 0) {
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
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return TRUE;
        }

    }
}
}
