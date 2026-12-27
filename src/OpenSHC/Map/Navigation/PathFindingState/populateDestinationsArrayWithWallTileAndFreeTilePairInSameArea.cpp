#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::Location::Point8ShortXY;
        using OpenSHC::Map::LogicHelpers::L_CRENEL;
        using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;
        using OpenSHC::Map::Navigation::Algorithms::XYPair;
        using OpenSHC::Map::Navigation::Enums::PFC_SEARCH_GENERATION_LIMIT;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A8520
        // FUNCTION: STRONGHOLDCRUSADER 0x004A83B0
        void PathFindingState::populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea(
            int tile, int maxDestinations, dword area, int playerID)
        {
            int const startY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int const startX = tile - DAT_ViewportRenderState.translationMatrix[startY].addXgetTile;
            int destinationCount = 0;
            this->searchGeneration++;
            if (this->searchGeneration > PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.readIndex = 0;
            maxDestinations *= 2;
            if (maxDestinations > countof(this->searchQueue.destinationsArray)) {
                maxDestinations = countof(this->searchQueue.destinationsArray);
            } else if (maxDestinations < 50) {
                maxDestinations = 50;
            }
            this->searchQueue.tilesQueue[0] = tile;
            this->searchQueue.yQueue[0] = (short)startY;
            this->searchQueue.xQueue[0] = (short)startX;
            DAT_TileMapState.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                // the original reuses the tile parameter for the tile being visited, here and in the second pass (it
                // lives in the parameter's stack slot)
                tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if ((uint)tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const tileX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const tileY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT || this->searchQueue.currentDistance > 10) {
                    break;
                }
                for (int direction = 0; direction < CD_UPPER_LIMIT; ++direction) {
                    int const neighbour = DAT_TileMapState.directionTranslationMatrix[tileY][direction] + tile;
                    if (DAT_TileMapState.WalkLayer[neighbour] != this->searchGeneration
                        && (area == DAT_TileMapState.PathConnectionLayer[neighbour]
                            || DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                   playerID, area, DAT_TileMapState.PathConnectionLayer[neighbour], 0)
                                != 0)) {
                        // queue tiles in the area, or in one the player reaches without climbing
                        DAT_TileMapState.CertainPathLayer[neighbour] = (short)this->searchQueue.currentDistance + 1;
                        DAT_TileMapState.WalkLayer[neighbour] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].short_.xOffset
                            + tileX;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].short_.yOffset
                            + tileY;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = neighbour;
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
            // free tiles next to an enemy wall first
            this->searchQueue.readIndex = 0;
            // do-while behind a guard: a for-loop tests writeIndex through a register instead of the memory operand
            if (this->searchQueue.writeIndex > 0) {
                // a pointer to tile2OrAHelper of the next destination: indexing destinationsArray instead anchors the
                // loop on tile1 and changes the stores
                int* pDestination = &this->searchQueue.destinationsArray[0].tile2OrAHelper;
                do {
                    tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    // no wall, tower, gatehouse, crenel or keep
                    if ((DAT_TileMapState.LogicLayer[tile] & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                        == 0) {
                        int const tileY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                        int const tileX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                        // walking the offsets by pointer (not by index) is what adds offset.x before tileX, as in
                        // the original
                        for (XYPair const* offset = DAT_ClimbLogicDefinedData.CardinalHorizontalFirstSearchOrder;
                            (int)offset < (int)(DAT_ClimbLogicDefinedData.CardinalHorizontalFirstSearchOrder
                                + countof(DAT_ClimbLogicDefinedData.CardinalHorizontalFirstSearchOrder));
                            offset++) {
                            int const wallTile
                                = DAT_ViewportRenderState.translationMatrix[offset->y + tileY].addXgetTile + offset->x
                                + tileX;
                            // an enemy wall, tower, gatehouse or crenel
                            if ((DAT_TileMapState.LogicLayer[wallTile] & (L_WALL_OR_GATEHOUSE | L_CRENEL)) != 0
                                && (DAT_TileMapState.LogicLayer[wallTile] & L_CRENEL_MERLON) == 0
                                && (DAT_TileMapState.WallOwnerLayer[wallTile] & WO_OWNER_MASK) + 1 != playerID) {
                                if (wallTile != 0) {
                                    *pDestination = wallTile;
                                    destinationCount++;
                                    pDestination[-1] = tile;
                                    pDestination += 3;
                                    if (destinationCount >= maxDestinations) {
                                        return;
                                    }
                                    this->searchQueue.tilesQueue[this->searchQueue.readIndex] = -1;
                                }
                                break;
                            }
                        }
                    }
                    this->searchQueue.readIndex++;
                    // Match-driven: the barrier makes the reload of readIndex a block temporary (one scratch
                    // rotation step), not a candidate, so the third pass takes ecx for its index temporary
                    _ReadWriteBarrier();
                } while (this->searchQueue.readIndex < this->searchQueue.writeIndex);
            }
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int const freeTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                // no wall, tower, gatehouse, crenel or keep, and not taken by a wall pair
                if ((DAT_TileMapState.LogicLayer[freeTile] & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                        == 0
                    && freeTile != -1) {
                    this->searchQueue.destinationsArray[destinationCount].tile1 = freeTile;
                    this->searchQueue.destinationsArray[destinationCount].tile2OrAHelper = 0;
                    destinationCount++;
                    if (destinationCount >= maxDestinations) {
                        return;
                    }
                }
            }
            this->searchQueue.destinationsArray[destinationCount].tile1 = 0;
            this->searchQueue.destinationsArray[destinationCount].tile2OrAHelper = 0;
        }

    }
}
}
