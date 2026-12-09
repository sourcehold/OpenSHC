#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_APPLE;
        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT;

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A75B0
        void PathFindingState::pathfindingForAttacksUnk(
            int tribeID, int buildingID, int maxDestinations, dword area, int playerID)
        {
            int _destIndex = 0;
            int const _buildingY = DAT_BuildingsState::instance.buildings[buildingID].y;
            int _size = DAT_BuildingsState::instance.buildings[buildingID].widthOrHeight;
            int const _buildingX = DAT_BuildingsState::instance.buildings[buildingID].x;
            int const _foundationHeight
                = DAT_TileMapState::instance.DefaultHeightLayer[DAT_BuildingsState::instance.buildings[buildingID]
                        .currentTilePositionAdjusted];
            int const _targetUnitID = DAT_TribesState::instance.tribes[tribeID].selectionTargetUnitID;
            BOOLEnum const _assassinsTribe = MACRO_CALL_MEMBER(
                OpenSHC::Map::Units::TribesState_Func::isTribeAllAssassins, DAT_TribesState::ptr)(tribeID);
            maxDestinations *= 2;
            if (maxDestinations > 500) {
                maxDestinations = 500;
            } else if (maxDestinations < 50) {
                maxDestinations = 50;
            }
            // first the access tiles right around the building, each with the building tile it faces
            int _count = DAT_BuildingDefinedData::instance.BuildingAccessibleTilesCount[_size];
            int _index = 0;
            int _i;
            for (_i = 0; _i < _count; _i++) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingEntrancesOffset,
                    DAT_BuildingsState::ptr)(_size, 1, _index, 0);
                int const _tile = DAT_ViewportRenderState::instance
                                      .translationMatrix[_buildingY + DAT_BuildingsState::instance.DAT_TempYOffset]
                                      .addXgetTile
                    + DAT_BuildingsState::instance.DAT_TempXOffset + _buildingX;
                if (abs(_foundationHeight - DAT_TileMapState::instance.HeightLayer[_tile]) < 0x20
                    && (DAT_TileMapState::instance.PathConnectionLayer[_tile] == area
                        || MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                 calculateCanPlayerUnitsNavigateToAreaFromArea,
                               DAT_PathFindingState::ptr)(
                               playerID, area, DAT_TileMapState::instance.PathConnectionLayer[_tile], 0)
                            != 0
                        || (_assassinsTribe != FALSE
                            && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                     calculateCanReachUsingCachedAreaLogic,
                                   DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[_targetUnitID].tile, _tile)
                                != FALSE))
                    && abs(DAT_BuildingsState::instance.buildings[buildingID].terrainHeightUnk
                           - DAT_TileMapState::instance.HeightLayer[_tile])
                        < 0x10) {
                    this->searchQueue.destinationsArray[_destIndex].tile1 = _tile;
                    this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = 0;
                    for (int _direction = 0; _direction < 4; _direction++) {
                        int const _buildingTile
                            = DAT_ViewportRenderState::instance
                                  .translationMatrix[DAT_ClimbLogicDefinedData::instance
                                                         .CardinalHorizontalFirstSearchOrder[_direction]
                                                         .y
                                      + DAT_BuildingsState::instance.DAT_TempYOffset + _buildingY]
                                  .addXgetTile
                            + DAT_ClimbLogicDefinedData::instance.CardinalHorizontalFirstSearchOrder[_direction].x
                            + DAT_BuildingsState::instance.DAT_TempXOffset + _buildingX;
                        if ((DAT_TileMapState::instance.LogicLayer[_buildingTile]
                                & (L_FARM_FIELD_WHEAT | L_FARM_FIELD_HOP | L_FARM_FIELD_APPLE | L_FARM_FIELD_DAIRY))
                                == 0
                            && DAT_TileMapState::instance.BuildingLayer[_buildingTile] == buildingID) {
                            this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = _buildingTile;
                            break;
                        }
                    }
                    _destIndex++;
                    if (_destIndex >= maxDestinations) {
                        return;
                    }
                }
                _index++;
                if (_index >= _count) {
                    _index = 0;
                }
            }
            // then the rings of larger footprints, allowing a bigger step in height each ring
            _size++;
            // the explicit guard keeps the tolerance's first store behind the loop entry test, as in the original
            if (_size < 14) {
                int _heightTolerance = 0x20;
                for (; _size < 14; _size++) {
                    _count = DAT_BuildingDefinedData::instance.BuildingAccessibleTilesCount[_size];
                    int _ringIndex = 0;
                    for (_i = 0; _i < _count; _i++) {
                        MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::setupBuildingEntrancesOffset,
                            DAT_BuildingsState::ptr)(_size, 1, _ringIndex, 0);
                        uint const _y = _buildingY + DAT_BuildingsState::instance.DAT_TempYOffset;
                        uint const _x = DAT_BuildingsState::instance.DAT_TempXOffset + _buildingX;
                        if (_x > MC_MAP_XY_LIMIT_INCLUSIVE || _y > MC_MAP_XY_LIMIT_INCLUSIVE
                            || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[_y * MC_MAP_XY_LIMIT + _x]
                                == 0) {
                            continue;
                        }
                        int const _tile = DAT_ViewportRenderState::instance.translationMatrix[_y].addXgetTile
                            + DAT_BuildingsState::instance.DAT_TempXOffset + _buildingX;
                        if (abs(_foundationHeight - DAT_TileMapState::instance.HeightLayer[_tile]) < 0x20
                            && (DAT_TileMapState::instance.PathConnectionLayer[_tile] == area
                                || MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                         calculateCanPlayerUnitsNavigateToAreaFromArea,
                                       DAT_PathFindingState::ptr)(
                                       playerID, area, DAT_TileMapState::instance.PathConnectionLayer[_tile], 0)
                                    != 0
                                || (_assassinsTribe != FALSE
                                    && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::
                                                             calculateCanReachUsingCachedAreaLogic,
                                           DAT_PathFindingState::ptr)(
                                           DAT_UnitsState::instance.units[_targetUnitID].tile, _tile)
                                        != FALSE))
                            && abs(DAT_BuildingsState::instance.buildings[buildingID].terrainHeightUnk
                                   - DAT_TileMapState::instance.HeightLayer[_tile])
                                < _heightTolerance) {
                            this->searchQueue.destinationsArray[_destIndex].tile1 = _tile;
                            this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = 0;
                            _destIndex++;
                            if (_destIndex >= maxDestinations) {
                                return;
                            }
                        }
                        _ringIndex++;
                        if (_ringIndex >= _count) {
                            _ringIndex = 0;
                        }
                    }
                    _heightTolerance += 0x10;
                }
            }
            this->searchQueue.destinationsArray[_destIndex].tile1 = 0;
            this->searchQueue.destinationsArray[_destIndex].tile2OrAHelper = 0;
        }

    }
}
}
