// Best raw score kept for SHC_3BB0A8C1_0x004A79A0 pathPlanningForTribe: 81.4% (reccmp, build of fe9cea36df),
// source as of fe9cea36df (src/OpenSHC/Map/Navigation/PathFindingState/pathPlanningForTribe.cpp). Replaced in the commit that added this
// file by the queue element read at every use in the two ring loops (raw 79.9, delta 8 -> 4, kind 0.9723 -> 0.9847). Not built: see status/best-raw/README.md.

#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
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

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A79A0
        void PathFindingState::pathPlanningForTribe(
            uint tribeID, undefined4 targetUnitID, uint x, uint y, int unitCount, dword area, int playerID)
        {
            int _destIndex = 0;
            BOOLEnum const _assassinsTribe = DAT_TribesState.isTribeAllAssassins(tribeID);
            if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
                return;
            }
            this->searchGeneration++;
            if (this->searchGeneration > 32000) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(160800, 0, (void*)((int)(DAT_TileMapState.WalkLayer)));
            }
            unitCount *= 2;
            if (unitCount > 500) {
                unitCount = 500;
            } else if (unitCount < 50) {
                unitCount = 50;
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = (short)y;
            this->searchQueue.xQueue[0] = (short)x;
            int const _startTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            this->searchQueue.tilesQueue[0] = _startTile;
            DAT_TileMapState.CertainPathLayer[_startTile] = (short)this->searchQueue.currentDistance;
            // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
            if ((int)y > 12345678) {
                DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            } else if ((int)y > 87654321) {
                DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            } else {
                DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            }
            // collect the tiles within 10 steps that the tribe can reach
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT || this->searchQueue.currentDistance > 10) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int const _next = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState.WalkLayer[_next] == this->searchGeneration) {
                        continue;
                    }
                    int const _nextArea = DAT_TileMapState.PathConnectionLayer[_next];
                    if (area != _nextArea
                        && DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                               playerID, area, _nextArea, 0)
                            == 0) {
                        if (_assassinsTribe == FALSE) {
                            continue;
                        }
                        if (DAT_PathFindingState.calculateCanReachUsingCachedAreaLogic(_startTile, _next) == FALSE) {
                            continue;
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
                        // Match-driven: two tests that fall away (three identical arms); extra uses at register
                        // colouring
                        if ((int)tribeID > 12345678) {
                            this->searchQueue.writeIndex = 0;
                        } else if ((int)tribeID > 87654321) {
                            this->searchQueue.writeIndex = 0;
                        } else {
                            this->searchQueue.writeIndex = 0;
                        }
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
                int _startHeight = DAT_TileMapState.HeightLayer[_startTile];
                if ((DAT_TileMapState.LogicLayer[_startTile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    _startHeight += DAT_BuildingsState.getBuildingHeightForBuildingID(
                        DAT_TileMapState.BuildingLayer[_startTile]);
                }
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                int _height = DAT_TileMapState.HeightLayer[_tile];
                if ((DAT_TileMapState.LogicLayer[_tile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    _height += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[_tile]);
                }
                int const _yDistance = abs(y - this->searchQueue.yQueue[this->searchQueue.readIndex]);
                int _distance = abs(x - this->searchQueue.xQueue[this->searchQueue.readIndex]);
                if (_distance <= _yDistance) {
                    _distance = _yDistance;
                }
                if (_distance == 2 && abs(_startHeight - _height) < 0x20) {
                    this->searchQueue.destinationsArray[_destIndex].tile1
                        = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = 1;
                    _destIndex++;
                    if (_destIndex >= unitCount) {
                        return;
                    }
                }
            }
            // the adjacent ring only when the first one found too few destinations
            if (_destIndex < 5) {
                for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                    this->searchQueue.readIndex++) {
                    int _startHeight = DAT_TileMapState.HeightLayer[_startTile];
                    if ((DAT_TileMapState.LogicLayer[_startTile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                        _startHeight += DAT_BuildingsState.getBuildingHeightForBuildingID(
                            DAT_TileMapState.BuildingLayer[_startTile]);
                    }
                    int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    int _height = DAT_TileMapState.HeightLayer[_tile];
                    if ((DAT_TileMapState.LogicLayer[_tile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                        _height
                            += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[_tile]);
                    }
                    int const _yDistance = abs(y - this->searchQueue.yQueue[this->searchQueue.readIndex]);
                    int _distance = abs(x - this->searchQueue.xQueue[this->searchQueue.readIndex]);
                    if (_distance <= _yDistance) {
                        _distance = _yDistance;
                    }
                    if (_distance == 1 && abs(_startHeight - _height) < 0x20) {
                        this->searchQueue.destinationsArray[_destIndex].tile1
                            = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                        this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = 1;
                        _destIndex++;
                        if (_destIndex >= unitCount) {
                            return;
                        }
                    }
                }
            }
            // then everything further out, at any height
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int const _yDistance = abs(y - this->searchQueue.yQueue[this->searchQueue.readIndex]);
                int _distance = abs(x - this->searchQueue.xQueue[this->searchQueue.readIndex]);
                if (_distance <= _yDistance) {
                    _distance = _yDistance;
                }
                if (_distance > 2) {
                    this->searchQueue.destinationsArray[_destIndex].tile1
                        = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = 0;
                    _destIndex++;
                    if (_destIndex >= unitCount) {
                        return;
                    }
                }
            }
            this->searchQueue.destinationsArray[_destIndex].tile1 = 0;
            this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = 0;
        }

    }
}
}
