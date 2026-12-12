#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::Navigation::Enums::PFC_SEARCH_GENERATION_LIMIT;

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A79A0
        void PathFindingState::pathPlanningForTribe(
            uint tribeID, undefined4 targetUnitID, uint x, uint y, int unitCount, dword area, int playerID)
        {
            int destinationCount = 0;
            BOOLEnum const isAssassinsTribe = MACRO_CALL_MEMBER(
                OpenSHC::Map::Units::TribesState_Func::isTribeAllAssassins, DAT_TribesState::ptr)(tribeID);
            if (x > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return;
            }
            if (y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
                return;
            }
            this->searchGeneration++;
            if (this->searchGeneration > PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            unitCount *= 2;
            if (unitCount > countof(this->searchQueue.destinationsArray)) {
                unitCount = countof(this->searchQueue.destinationsArray);
            } else if (unitCount < 50) {
                unitCount = 50;
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = (short)y;
            this->searchQueue.xQueue[0] = (short)x;
            int const startTile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            this->searchQueue.tilesQueue[0] = startTile;
            DAT_TileMapState::instance.CertainPathLayer[startTile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            // collect the tiles within 10 steps that the tribe can reach
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const tileX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const tileY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT || this->searchQueue.currentDistance > 10) {
                    break;
                }
                for (int direction = 0; direction < CD_UPPER_LIMIT; direction++) {
                    int const neighbour
                        = DAT_TileMapState::instance.directionTranslationMatrix[tileY][direction] + tile;
                    if (DAT_TileMapState::instance.WalkLayer[neighbour] == this->searchGeneration) {
                        continue;
                    }
                    int const neighbourArea = DAT_TileMapState::instance.PathConnectionLayer[neighbour];
                    if (area != neighbourArea
                        && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                 calculateCanPlayerUnitsNavigateToAreaFromArea,
                               DAT_PathFindingState::ptr)(playerID, area, neighbourArea, 0)
                            == 0) {
                        if (!isAssassinsTribe) {
                            continue;
                        }
                        if (!MACRO_CALL_MEMBER(
                                OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanReachUsingCachedAreaLogic,
                                DAT_PathFindingState::ptr)(startTile, neighbour)) {
                            continue;
                        }
                    }
                    DAT_TileMapState::instance.CertainPathLayer[neighbour]
                        = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[neighbour] = (short)this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].short_.xOffset
                        + tileX;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].short_.yOffset
                        + tileY;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = neighbour;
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
            // first the ring two tiles away, at a similar height
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int startHeight = DAT_TileMapState::instance.HeightLayer[startTile];
                if ((DAT_TileMapState::instance.LogicLayer[startTile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    startHeight += MACRO_CALL_MEMBER(
                        OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                        DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[startTile]);
                }
                int const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                int height = DAT_TileMapState::instance.HeightLayer[tile];
                if ((DAT_TileMapState::instance.LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    height += MACRO_CALL_MEMBER(
                        OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                        DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[tile]);
                }
                int const yDistance = abs(y - this->searchQueue.yQueue[this->searchQueue.readIndex]);
                int distance = abs(x - this->searchQueue.xQueue[this->searchQueue.readIndex]);
                if (distance <= yDistance) {
                    distance = yDistance;
                }
                if (distance == 2 && abs(startHeight - height) < 32) {
                    this->searchQueue.destinationsArray[destinationCount].tile1
                        = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    this->searchQueue.destinationsArray[destinationCount].tile2OrAHelper = 1;
                    destinationCount++;
                    if (destinationCount >= unitCount) {
                        return;
                    }
                }
            }
            // the adjacent ring only when the first one found too few destinations
            if (destinationCount < 5) {
                for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                    this->searchQueue.readIndex++) {
                    int startHeight = DAT_TileMapState::instance.HeightLayer[startTile];
                    if ((DAT_TileMapState::instance.LogicLayer[startTile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                        startHeight += MACRO_CALL_MEMBER(
                            OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                            DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[startTile]);
                    }
                    int const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    int height = DAT_TileMapState::instance.HeightLayer[tile];
                    if ((DAT_TileMapState::instance.LogicLayer[tile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                        height += MACRO_CALL_MEMBER(
                            OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                            DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[tile]);
                    }
                    int const yDistance = abs(y - this->searchQueue.yQueue[this->searchQueue.readIndex]);
                    int distance = abs(x - this->searchQueue.xQueue[this->searchQueue.readIndex]);
                    if (distance <= yDistance) {
                        distance = yDistance;
                    }
                    if (distance == 1 && abs(startHeight - height) < 32) {
                        this->searchQueue.destinationsArray[destinationCount].tile1
                            = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                        this->searchQueue.destinationsArray[destinationCount].tile2OrAHelper = 1;
                        destinationCount++;
                        if (destinationCount >= unitCount) {
                            return;
                        }
                    }
                }
            }
            // then everything further out, at any height
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int const yDistance = abs(y - this->searchQueue.yQueue[this->searchQueue.readIndex]);
                int distance = abs(x - this->searchQueue.xQueue[this->searchQueue.readIndex]);
                if (distance <= yDistance) {
                    distance = yDistance;
                }
                if (distance > 2) {
                    this->searchQueue.destinationsArray[destinationCount].tile1
                        = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    this->searchQueue.destinationsArray[destinationCount].tile2OrAHelper = 0;
                    destinationCount++;
                    if (destinationCount >= unitCount) {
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
