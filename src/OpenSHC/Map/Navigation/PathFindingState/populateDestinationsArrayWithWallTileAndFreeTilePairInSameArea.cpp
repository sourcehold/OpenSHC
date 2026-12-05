#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"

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

        // FUNCTION: STRONGHOLDCRUSADER 0x004A83B0
        void PathFindingState::populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea(
            int tile, int maxDestinations, dword area, int playerID)
        {
            int* _pDestination;
            XYPair* _offset;
            int _candidate;
            int _dIndex;
            int _tileY;
            int _tileX;
            int _tile2;
            uint _tile;
            int _x;
            int _y;
            _tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            _tileX = tile - DAT_ViewportRenderState::instance.translationMatrix[_tileY].addXgetTile;
            _dIndex = 0;
            this->searchGeneration++;
            if (this->searchGeneration > 32000) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    0x27420, 0, (void*)((int)(DAT_TileMapState::instance.WalkLayer)));
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.readIndex = 0;
            maxDestinations *= 2;
            if (maxDestinations > 500) {
                maxDestinations = 500;
            } else if (maxDestinations < 50) {
                maxDestinations = 50;
            }
            this->searchQueue.tilesQueue[0] = tile;
            this->searchQueue.yQueue[0] = (short)_tileY;
            this->searchQueue.xQueue[0] = (short)_tileX;
            DAT_TileMapState::instance.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT || this->searchQueue.currentDistance > 10) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; ++_direction) {
                    _candidate = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState::instance.WalkLayer[_candidate] != this->searchGeneration
                        && (area == DAT_TileMapState::instance.PathConnectionLayer[_candidate]
                            || MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                     calculateCanPlayerUnitsNavigateToAreaFromArea,
                                   DAT_PathFindingState::ptr)(playerID, area,
                                   (dword)((
                                       int)((int)(short)DAT_TileMapState::instance.PathConnectionLayer[_candidate])),
                                   0)
                                != 0)) {
                        /*
                          queue tiles in area that are navigatible by this player without climbing
                         */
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
            this->searchQueue.readIndex = 0;
            if (0 < (int)this->searchQueue.writeIndex) {
                _pDestination = &this->searchQueue.destinationsArray[0].tile2OrAHelper;
                do {
                    _tile2 = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    /*
                      no wall tower gatehouse crenel nor keep
                     */
                    if ((DAT_TileMapState::instance.LogicLayer[_tile2]
                            & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                        == 0) {
                        _offset = DAT_ClimbLogicDefinedData::instance.CardinalHorizontalFirstSearchOrder;
                        do {
                            int _candidate2 = DAT_ViewportRenderState::instance
                                                  .translationMatrix[_offset->y
                                                      + (int)this->searchQueue.yQueue[this->searchQueue.readIndex]]
                                                  .addXgetTile
                                + _offset->x + (int)this->searchQueue.xQueue[this->searchQueue.readIndex];
                            if ((DAT_TileMapState::instance.LogicLayer[_candidate2] & (L_WALL_OR_GATEHOUSE | L_CRENEL))
                                    != 0
                                && (DAT_TileMapState::instance.LogicLayer[_candidate2] & L_CRENEL_VARIATIONUnk) == 0
                                && (DAT_TileMapState::instance.WallOwnerLayer[_candidate2] & WO_OWNER_MASK) + 1
                                    != playerID) {
                                /*
                                  candidate 2 is wall tower gatehouse, or crenel (variation)
                                 */
                                if (_candidate2 != 0) {
                                    *_pDestination = _candidate2;
                                    _dIndex++;
                                    ((PathHelper12*)(_pDestination - 1))->tile1 = _tile2;
                                    _pDestination += 3;
                                    if (_dIndex >= maxDestinations) {
                                        return;
                                    }
                                    this->searchQueue.tilesQueue[this->searchQueue.readIndex] = -1;
                                }
                                break;
                            }
                            _offset++;
                        } while ((int)_offset
                            < (int)&DAT_ClimbLogicDefinedData::instance.CardinalHorizontalFirstSearchOrder[4]);
                    }
                    this->searchQueue.readIndex++;
                } while ((int)this->searchQueue.readIndex < (int)this->searchQueue.writeIndex);
            }
            this->searchQueue.readIndex = 0;
            if (0 < (int)this->searchQueue.writeIndex) {
                _pDestination
                    = &((PathFindingStatePartB*)(this->climbData + 200))->destinationsArray[_dIndex].tile2OrAHelper;
                do {
                    int const _freeTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    /*
                      no wall tower gatehouse crenel nor keep
                     */
                    if ((DAT_TileMapState::instance.LogicLayer[_freeTile]
                            & (L_WALL_OR_GATEHOUSE | L_CRENEL | L_KEEP_NON_MANOR_HOUSE))
                            == 0
                        && _freeTile != -1) {
                        ((PathHelper12*)(_pDestination - 1))->tile1 = _freeTile;
                        *_pDestination = 0;
                        _dIndex++;
                        _pDestination += 3;
                        if (_dIndex >= maxDestinations) {
                            return;
                        }
                    }
                    this->searchQueue.readIndex++;
                } while ((int)this->searchQueue.readIndex < (int)this->searchQueue.writeIndex);
            }
            this->searchQueue.destinationsArray[_dIndex].tile1 = 0;
            ((PathFindingStatePartB*)(this->climbData + 200))->destinationsArray[_dIndex].tile2OrAHelper = 0;
            return;
        }

    }
}
}
