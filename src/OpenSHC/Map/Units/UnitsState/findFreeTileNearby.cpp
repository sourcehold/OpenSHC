#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005371F0
        uint UnitsState::findFreeTileNearby(uint unitID, uint tile)
        {
            dword _areaAtUnit
                = DAT_TileMapState::instance.PathConnectionLayer[DAT_UnitsState::instance.units[unitID].tile];
            int _originY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            int _originX = tile - DAT_ViewportRenderState::instance.translationMatrix[_originY].addXgetTile;
            /* original_y-2 */
            uint _northTile = DAT_ViewportRenderState::instance.translationMatrix[_originY - 2].addXgetTile + _originX;
            if (MACRO_CALL_MEMBER(
                    OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                    DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[unitID].owner, _areaAtUnit,
                    DAT_TileMapState::instance.PathConnectionLayer[_northTile], 0)
                == 0) {
                _northTile = 0;
            }
            /* original_x+2 */
            uint _eastTile = DAT_ViewportRenderState::instance.translationMatrix[_originY].addXgetTile + 2 + _originX;
            if (MACRO_CALL_MEMBER(
                    OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                    DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[unitID].owner, _areaAtUnit,
                    DAT_TileMapState::instance.PathConnectionLayer[_eastTile], 0)
                == 0) {
                _eastTile = 0;
            }
            /* original_y+2 */
            uint _southTile = DAT_ViewportRenderState::instance.translationMatrix[_originY + 2].addXgetTile + _originX;
            if (MACRO_CALL_MEMBER(
                    OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                    DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[unitID].owner, _areaAtUnit,
                    DAT_TileMapState::instance.PathConnectionLayer[_southTile], 0)
                == 0) {
                _southTile = 0;
            }
            /* original_x-2 */
            uint _westTile = DAT_ViewportRenderState::instance.translationMatrix[_originY].addXgetTile - 2 + _originX;
            if (MACRO_CALL_MEMBER(
                    OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                    DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[unitID].owner, _areaAtUnit,
                    DAT_TileMapState::instance.PathConnectionLayer[_westTile], 0)
                == 0) {
                _westTile = 0;
            }
            if ((_westTile | _southTile | _eastTile | _northTile) == 0) {
                return 0;
            }
            if ((_northTile != 0 || _southTile != 0)
                && ((DAT_TileMapState::instance
                            .LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[_originY].addXgetTile
                                + _originX - 1]
                        & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0
                    || (DAT_TileMapState::instance
                               .LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[_originY].addXgetTile
                                   + _originX + 1]
                           & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0)) {
                _southTile = 0;
                _northTile = 0;
            }
            if ((_westTile != 0 || _eastTile != 0)
                && ((DAT_TileMapState::instance
                            .LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[_originY - 1].addXgetTile
                                + _originX]
                        & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0
                    || (DAT_TileMapState::instance
                               .LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[_originY + 1].addXgetTile
                                   + _originX]
                           & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0)) {
                _eastTile = 0;
                _westTile = 0;
            }
            if (_northTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData::instance.field_0x1213c[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData::instance.field_0x1213c[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[_checkX + _checkY * MC_MAP_XY_LIMIT]
                        == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState::instance.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData::instance.field_0x1213c[i].x + _originX;
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _northTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState::instance.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[_checkTile]]
                                    .buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _northTile = 0;
                        break;
                    }
                }
            }
            if (_eastTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData::instance.field_0x12184[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData::instance.field_0x12184[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[_checkX + _checkY * MC_MAP_XY_LIMIT]
                        == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState::instance.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData::instance.field_0x12184[i].x + _originX;
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _eastTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState::instance.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[_checkTile]]
                                    .buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _eastTile = 0;
                        break;
                    }
                }
            }
            if (_southTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData::instance.field_0x121cc[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData::instance.field_0x121cc[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[_checkX + _checkY * MC_MAP_XY_LIMIT]
                        == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState::instance.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData::instance.field_0x121cc[i].x + _originX;
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _southTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState::instance.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[_checkTile]]
                                    .buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _southTile = 0;
                        break;
                    }
                }
            }
            if (_westTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData::instance.field_0x12214[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData::instance.field_0x12214[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[_checkX + _checkY * MC_MAP_XY_LIMIT]
                        == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState::instance.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData::instance.field_0x12214[i].x + _originX;
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _westTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState::instance.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[_checkTile]]
                                    .buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _westTile = 0;
                        break;
                    }
                }
            }
            int _unitY = DAT_ViewportRenderState::instance
                             .tileTranslationMatrix_YComponent[DAT_UnitsState::instance.units[unitID].tile];
            int _unitX = DAT_UnitsState::instance.units[unitID].tile
                - DAT_ViewportRenderState::instance.translationMatrix[_unitY].addXgetTile;
            uint _closestTile = 0;
            int _closestDistance = 100000;
            if (_northTile != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                    DAT_DirectionAlgorithmState::ptr)(_northTile
                        - DAT_ViewportRenderState::instance
                            .translationMatrix[DAT_ViewportRenderState::instance
                                    .tileTranslationMatrix_YComponent[_northTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_northTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState::instance.distanceHigh < _closestDistance) {
                    _closestTile = _northTile;
                    _closestDistance = DAT_DirectionAlgorithmState::instance.distanceHigh;
                }
            }
            if (_southTile != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                    DAT_DirectionAlgorithmState::ptr)(_southTile
                        - DAT_ViewportRenderState::instance
                            .translationMatrix[DAT_ViewportRenderState::instance
                                    .tileTranslationMatrix_YComponent[_southTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_southTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState::instance.distanceHigh < _closestDistance) {
                    _closestTile = _southTile;
                    _closestDistance = DAT_DirectionAlgorithmState::instance.distanceHigh;
                }
            }
            if (_eastTile != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                    DAT_DirectionAlgorithmState::ptr)(_eastTile
                        - DAT_ViewportRenderState::instance
                            .translationMatrix[DAT_ViewportRenderState::instance
                                    .tileTranslationMatrix_YComponent[_eastTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_eastTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState::instance.distanceHigh < _closestDistance) {
                    _closestTile = _eastTile;
                    _closestDistance = DAT_DirectionAlgorithmState::instance.distanceHigh;
                }
            }
            if (_westTile != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                    DAT_DirectionAlgorithmState::ptr)(_westTile
                        - DAT_ViewportRenderState::instance
                            .translationMatrix[DAT_ViewportRenderState::instance
                                    .tileTranslationMatrix_YComponent[_westTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_westTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState::instance.distanceHigh < _closestDistance) {
                    _closestTile = _westTile;
                    _closestDistance = DAT_DirectionAlgorithmState::instance.distanceHigh;
                }
            }
            return _closestTile;
        }

    }
}
}
