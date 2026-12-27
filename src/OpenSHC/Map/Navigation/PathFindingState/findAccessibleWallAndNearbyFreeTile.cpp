#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/Map/Navigation/PathFindingStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A3390
        // FUNCTION: STRONGHOLDCRUSADER 0x004A3220
        BOOLEnum PathFindingState::findAccessibleWallAndNearbyFreeTile(
            uint unitID, int tile, int* pFreeTile, int* pDefensesTile)
        {
            // every other unit searches the directions in a different order
            uint const _firstDirection = (unitID & 1) * 4;
            this->searchGeneration++;
            this->calculations++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            int const _startY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int const _startX = tile - DAT_ViewportRenderState.translationMatrix[_startY].addXgetTile;
            this->searchQueue.yQueue[0] = _startY;
            this->searchQueue.tilesQueue[0] = tile;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.xQueue[0] = _startX;
            this->searchQueue.currentDistance = 1;
            DAT_TileMapState.CertainPathLayer[tile] = this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return FALSE;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return FALSE;
                }
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return FALSE;
                }
                // search up to the maximum distance, and only take a wall beyond the minimum distance
                if (this->searchQueue.currentDistance > STWS_MAX_DISTANCE) {
                    return FALSE;
                }
                if (this->searchQueue.currentDistance > STWS_MIN_DISTANCE
                    && (DAT_TileMapState.LogicLayer[_tile] & L_WALL_OR_GATEHOUSE) != 0) {
                    *pFreeTile = DAT_UnitsState.findFreeTileNearby(unitID, _tile);
                    if (*pFreeTile != 0) {
                        *pDefensesTile = _tile;
                        return TRUE;
                    }
                }
                for (uint _step = 0; _step < CD_UPPER_LIMIT; _step++) {
                    uint const _direction = (_firstDirection + _step) & 7;
                    int _next = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState.WalkLayer[_next] != this->searchGeneration
                        && (DAT_TileMapState.LogicLayer[_next] & (L_BORDER | L_BORDER_EDGE)) == 0) {
                        DAT_TileMapState.CertainPathLayer[_next] = this->searchQueue.currentDistance + 1;
                        DAT_TileMapState.WalkLayer[_next] = this->searchGeneration;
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
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return FALSE;
        }

    }
}
}
