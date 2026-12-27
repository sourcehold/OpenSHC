#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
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
        using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049D7B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0049D640
        BOOLEnum PathFindingState::isUnitConfinedToWallsOrKeep(int unitID)
        {
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            int const _area = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            this->searchQueue.yQueue[0] = DAT_UnitsState.units[unitID].y;
            this->searchQueue.xQueue[0] = DAT_UnitsState.units[unitID].x;
            int _startTile = DAT_UnitsState.units[unitID].tile;
            this->searchQueue.tilesQueue[0] = _startTile;
            DAT_TileMapState.CertainPathLayer[_startTile] = this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return TRUE;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return TRUE;
                }
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return TRUE;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; ++_direction) {
                    int _nextTile = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    uint const _logic = DAT_TileMapState.LogicLayer[_nextTile];
                    if (DAT_TileMapState.WalkLayer[_nextTile] != this->searchGeneration
                        && DAT_TileMapState.PathConnectionLayer[_nextTile] == _area) {
                        if ((_logic & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) == 0
                            || (_logic & L_CRENEL_MERLON) != 0) {
                            return FALSE;
                        }
                        DAT_TileMapState.CertainPathLayer[_nextTile] = this->searchQueue.currentDistance + 1;
                        DAT_TileMapState.WalkLayer[_nextTile] = this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset + _x;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset + _y;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _nextTile;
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
