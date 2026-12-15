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

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::Location::Point8ShortXY;
        using OpenSHC::Map::LogicHelpers::L_CRENEL;
        using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;
        using OpenSHC::Map::Navigation::Algorithms::XYPair;
        using OpenSHC::Map::Navigation::Enums::PFC_SEARCH_GENERATION_LIMIT;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A83B0
        void PathFindingState::populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea(
            int tile, int maxDestinations, dword area, int playerID)
        {
            int const startY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            int const startX = tile - DAT_ViewportRenderState::instance.translationMatrix[startY].addXgetTile;
            int destinationCount = 0;
            this->searchGeneration++;
            if (this->searchGeneration > PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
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
            DAT_TileMapState::instance.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                // the original reuses the tile parameter for the tile being visited, here and in the second pass (it
                // lives in the parameter's stack slot)
                tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if ((uint)tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const tileX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const tileY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT || this->searchQueue.currentDistance > 10) {
                    break;
                }
                for (int direction = 0; direction < CD_UPPER_LIMIT; ++direction) {
                    int const neighbour
                        = DAT_TileMapState::instance.directionTranslationMatrix[tileY][direction] + tile;
                    if (DAT_TileMapState::instance.WalkLayer[neighbour] != this->searchGeneration
                        && (area == DAT_TileMapState::instance.PathConnectionLayer[neighbour]
                            || MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                     calculateCanPlayerUnitsNavigateToAreaFromArea,
                                   DAT_PathFindingState::ptr)(
                                   playerID, area, DAT_TileMapState::instance.PathConnectionLayer[neighbour], 0)
                                != 0)) {
                        // queue tiles in the area, or in one the player reaches without climbing
                        DAT_TileMapState::instance.CertainPathLayer[neighbour]
                            = (short)this->searchQueue.currentDistance + 1;
                        DAT_TileMapState::instance.WalkLayer[neighbour] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction]
                                  .short_.xOffset
                            + tileX;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction]
                                  .short_.yOffset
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
                    if ((DAT_TileMapState::instance.LogicLayer[tile]
                            & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                        == 0) {
                        int const tileY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                        int const tileX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                        // walking the offsets by pointer (not by index) is what adds offset.x before tileX, as in
                        // the original
                        for (XYPair const* offset
                            = DAT_ClimbLogicDefinedData::instance.CardinalHorizontalFirstSearchOrder;
                            (int)offset < (int)(DAT_ClimbLogicDefinedData::instance.CardinalHorizontalFirstSearchOrder
                                + countof(DAT_ClimbLogicDefinedData::instance.CardinalHorizontalFirstSearchOrder));
                            offset++) {
                            int const wallTile
                                = DAT_ViewportRenderState::instance.translationMatrix[offset->y + tileY].addXgetTile
                                + offset->x + tileX;
                            // an enemy wall, tower, gatehouse or crenel
                            if ((DAT_TileMapState::instance.LogicLayer[wallTile] & (L_WALL_OR_GATEHOUSE | L_CRENEL))
                                    != 0
                                && (DAT_TileMapState::instance.LogicLayer[wallTile] & L_CRENEL_VARIATIONUnk) == 0
                                && (DAT_TileMapState::instance.WallOwnerLayer[wallTile] & WO_OWNER_MASK) + 1
                                    != playerID) {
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
                } while (this->searchQueue.readIndex < this->searchQueue.writeIndex);
            }
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int const freeTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                // no wall, tower, gatehouse, crenel or keep, and not taken by a wall pair
                if ((DAT_TileMapState::instance.LogicLayer[freeTile]
                        & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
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
