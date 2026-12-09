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
            BOOLEnum const _assassinsTribe = MACRO_CALL_MEMBER(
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
            if (this->searchGeneration > 32000) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    0x27420, 0, (void*)((int)(DAT_TileMapState::instance.WalkLayer)));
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
            int const _startTile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
            // Structurally closer (structural_diff kind 0.966 / delta 12 -> 0.968 / 9) but lower in raw match
            // (quick_diff 0.871 -> 0.798): store the start tile into the queue after the CertainPathLayer store,
            //
            //   DAT_TileMapState::instance.CertainPathLayer[_startTile] = (short)this->searchQueue.currentDistance;
            //   this->searchQueue.tilesQueue[0] = _startTile;
            //
            // which drops our two extra movzx, but moves the register assignment away from the
            // original's through the whole flood loop. The two extra jmp (the height passes reloading _startTile)
            // and the missing lea remain in both forms.
            this->searchQueue.tilesQueue[0] = _startTile;
            DAT_TileMapState::instance.CertainPathLayer[_startTile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            // collect the tiles within 10 steps that the tribe can reach
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT || this->searchQueue.currentDistance > 10) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int const _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState::instance.WalkLayer[_next] == this->searchGeneration) {
                        continue;
                    }
                    int const _nextArea = DAT_TileMapState::instance.PathConnectionLayer[_next];
                    if (area != _nextArea
                        && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                 calculateCanPlayerUnitsNavigateToAreaFromArea,
                               DAT_PathFindingState::ptr)(playerID, area, _nextArea, 0)
                            == 0) {
                        if (_assassinsTribe == FALSE) {
                            continue;
                        }
                        if (MACRO_CALL_MEMBER(
                                OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanReachUsingCachedAreaLogic,
                                DAT_PathFindingState::ptr)(_startTile, _next)
                            == FALSE) {
                            continue;
                        }
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_next] = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                        + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + _y;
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
            // Structurally closer (kind 0.966 -> 0.979, delta 12 -> 8, 327 instructions as in the original) but only
            // 57.8% instead of 71.7%: in the two height passes below, drop the _tile local and index the height, logic
            // and building layers with the queue entry each time:
            //
            //   int _height = DAT_TileMapState::instance.HeightLayer[QUEUED];
            //   if ((DAT_TileMapState::instance.LogicLayer[QUEUED] & L_KEEP_NON_MANOR_HOUSE) != 0) {
            //       _height += ...getBuildingHeightForBuildingID(DAT_TileMapState::instance.BuildingLayer[QUEUED]);
            //   }
            //
            // with QUEUED written out as this->searchQueue.tilesQueue[this->searchQueue.readIndex].
            // The repeated queue reads are CSE'd into the first one but leave the original's dead
            // `lea eax, [esi + edx*4 + 0x1bb40]; mov eax, ecx` before the logic test, and the tile goes to eax as
            // there. Left in both forms: the original keeps _startTile * 2 (shared by the CertainPathLayer store at the
            // top and the BuildingLayer[_startTile] reads in the passes) in its own stack slot (frame 0x18, ours 0x14),
            // so it reloads _startTile at the top of each pass instead of entering the pass with it in ecx (`jmp`
            // past the reload, twice). uint/non-const _startTile, a function-scope _startHeight, a pointer to the
            // start tile's building entry and WalkLayer[_startTile] at the top do not give that slot.
            // first the ring two tiles away, at a similar height
            for (this->searchQueue.readIndex = 0; this->searchQueue.readIndex < this->searchQueue.writeIndex;
                this->searchQueue.readIndex++) {
                int _startHeight = DAT_TileMapState::instance.HeightLayer[_startTile];
                if ((DAT_TileMapState::instance.LogicLayer[_startTile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    _startHeight += MACRO_CALL_MEMBER(
                        OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                        DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[_startTile]);
                }
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                int _height = DAT_TileMapState::instance.HeightLayer[_tile];
                if ((DAT_TileMapState::instance.LogicLayer[_tile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    _height += MACRO_CALL_MEMBER(
                        OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                        DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[_tile]);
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
                    int _startHeight = DAT_TileMapState::instance.HeightLayer[_startTile];
                    if ((DAT_TileMapState::instance.LogicLayer[_startTile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                        _startHeight += MACRO_CALL_MEMBER(
                            OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                            DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[_startTile]);
                    }
                    int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    int _height = DAT_TileMapState::instance.HeightLayer[_tile];
                    if ((DAT_TileMapState::instance.LogicLayer[_tile] & L_KEEP_NON_MANOR_HOUSE) != 0) {
                        _height += MACRO_CALL_MEMBER(
                            OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                            DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[_tile]);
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
