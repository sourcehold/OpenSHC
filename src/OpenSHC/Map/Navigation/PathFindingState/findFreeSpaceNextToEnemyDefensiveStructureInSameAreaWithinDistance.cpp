#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeInt.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;

        using OpenSHC::Map::Buildings::BT_MANORHOUSE;
        using OpenSHC::Map::Buildings::BT_STOCKPILE;
        using OpenSHC::Map::LogicHelpers::L_CRENEL;
        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

        using OpenSHC::Map::Buildings::BuildingTypeInt;
        using OpenSHC::Map::Navigation::Algorithms::XYPair;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A7F50
        void PathFindingState::findFreeSpaceNextToEnemyDefensiveStructureInSameAreaWithinDistance(
            int tile, int maxDestinations, int area, int playerID, int shortenedDistance, int direction)
        {
            int _dIndex = 0;
            int _maxDistance = 10;
            int const _origY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            int const _origX = tile - DAT_ViewportRenderState::instance.translationMatrix[_origY].addXgetTile;
            if (shortenedDistance == 1) {
                _maxDistance = 3;
            }
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            maxDestinations *= 2;
            if (maxDestinations > 500) {
                maxDestinations = 500;
            } else if (maxDestinations < 50) {
                maxDestinations = 50;
            }
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.tilesQueue[0] = tile;
            this->searchQueue.yQueue[0] = (short)_origY;
            this->searchQueue.xQueue[0] = (short)_origX;
            DAT_TileMapState::instance.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT
                    || this->searchQueue.currentDistance > _maxDistance) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int const _candidate
                        = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    // queue tiles in the same area, or in one the player reaches without climbing
                    if (DAT_TileMapState::instance.WalkLayer[_candidate] != this->searchGeneration
                        && (area == (short)DAT_TileMapState::instance.PathConnectionLayer[_candidate]
                            || MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                     calculateCanPlayerUnitsNavigateToAreaFromArea,
                                   DAT_PathFindingState::ptr)(
                                   playerID, area, (short)DAT_TileMapState::instance.PathConnectionLayer[_candidate], 0)
                                != 0)) {
                        DAT_TileMapState::instance.CertainPathLayer[_candidate]
                            = (short)this->searchQueue.currentDistance + 1;
                        DAT_TileMapState::instance.WalkLayer[_candidate] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.xOffset
                            + _x;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.yOffset
                            + _y;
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
            // free tiles next to an enemy defense first
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int const _freeTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if ((DAT_TileMapState::instance.LogicLayer[_freeTile]
                        & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                    == 0) {
                    // an enemy wall, tower, crenel or gatehouse next to the free tile
                    int _target = 0;
                    int const _freeY = this->searchQueue.yQueue[this->searchQueue.readIndex];
                    int const _freeX = this->searchQueue.xQueue[this->searchQueue.readIndex];
                    for (int _index = 0; _index < 4; _index++) {
                        XYPair const* const _offset
                            = &DAT_ClimbLogicDefinedData::instance
                                   .OrderedOrientationBasedCardinalDirectionList[direction][_index];
                        int const _candidate2
                            = DAT_ViewportRenderState::instance.translationMatrix[_offset->y + _freeY].addXgetTile
                            + _offset->x + _freeX;
                        if ((DAT_TileMapState::instance.LogicLayer[_candidate2]
                                & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                                == 0
                            || (DAT_TileMapState::instance.LogicLayer[_candidate2] & L_STOCKPILEUnk) != 0) {
                            continue;
                        }
                        // the team test is written in both arms as in the original: that gives _target its slot
                        if (DAT_TileMapState::instance.BuildingLayer[_candidate2] == 0) {
                            if (DAT_GameState::instance.mapAndTime.playerTeams
                                    [(DAT_TileMapState::instance.WallOwnerLayer[_candidate2] & WO_OWNER_MASK) + 1]
                                != DAT_GameState::instance.mapAndTime.playerTeams[playerID]) {
                                _target = _candidate2;
                                break;
                            }
                        } else {
                            BuildingTypeInt const _buildingType
                                = (short)DAT_BuildingsState::instance
                                      .buildings[DAT_TileMapState::instance.BuildingLayer[_candidate2]]
                                      .buildingType;
                            // one unsigned compare for manor house..stronghold; two bounds emit two compares
                            if (_buildingType != BT_STOCKPILE && (uint)(_buildingType - BT_MANORHOUSE) > 2
                                && DAT_GameState::instance.mapAndTime.playerTeams
                                        [(DAT_TileMapState::instance.WallOwnerLayer[_candidate2] & WO_OWNER_MASK) + 1]
                                    != DAT_GameState::instance.mapAndTime.playerTeams[playerID]) {
                                _target = _candidate2;
                                break;
                            }
                        }
                    }
                    if ((shortenedDistance != 1 || DAT_TileMapState::instance.UnitLayer[_target] == 0)
                        && _target != 0) {
                        this->searchQueue.destinationsArray[_dIndex].tile1 = _freeTile;
                        this->searchQueue.destinationsArray[_dIndex].tile2OrAHelper = _target;
                        _dIndex++;
                        if (_dIndex >= maxDestinations) {
                            return;
                        }
                        this->searchQueue.tilesQueue[this->searchQueue.readIndex] = -1;
                    }
                }
            }
            // then the free tiles without a target
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int const _freeTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if ((DAT_TileMapState::instance.LogicLayer[_freeTile]
                        & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                        == 0
                    && _freeTile != -1) {
                    this->searchQueue.destinationsArray[_dIndex].tile1 = _freeTile;
                    this->searchQueue.destinationsArray[_dIndex].tile2OrAHelper = 0;
                    _dIndex++;
                    if (_dIndex >= maxDestinations) {
                        return;
                    }
                }
            }
            this->searchQueue.destinationsArray[_dIndex].tile1 = 0;
            this->searchQueue.destinationsArray[_dIndex].tile2OrAHelper = 0;
        }

    }
}
}
