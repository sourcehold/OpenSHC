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
            dword _areaAtUnit = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            int _originY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int _originX = tile - DAT_ViewportRenderState.translationMatrix[_originY].addXgetTile;
            /* original_y-2 */
            uint _northTile = DAT_ViewportRenderState.translationMatrix[_originY - 2].addXgetTile + _originX;
            if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(DAT_UnitsState.units[unitID].owner,
                    _areaAtUnit, DAT_TileMapState.PathConnectionLayer[_northTile], 0)
                == 0) {
                _northTile = 0;
            }
            /* original_x+2 */
            uint _eastTile = DAT_ViewportRenderState.translationMatrix[_originY].addXgetTile + 2 + _originX;
            if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                    DAT_UnitsState.units[unitID].owner, _areaAtUnit, DAT_TileMapState.PathConnectionLayer[_eastTile], 0)
                == 0) {
                _eastTile = 0;
            }
            /* original_y+2 */
            uint _southTile = DAT_ViewportRenderState.translationMatrix[_originY + 2].addXgetTile + _originX;
            if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(DAT_UnitsState.units[unitID].owner,
                    _areaAtUnit, DAT_TileMapState.PathConnectionLayer[_southTile], 0)
                == 0) {
                _southTile = 0;
            }
            /* original_x-2 */
            uint _westTile = DAT_ViewportRenderState.translationMatrix[_originY].addXgetTile - 2 + _originX;
            if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                    DAT_UnitsState.units[unitID].owner, _areaAtUnit, DAT_TileMapState.PathConnectionLayer[_westTile], 0)
                == 0) {
                _westTile = 0;
            }
            if ((_westTile | _southTile | _eastTile | _northTile) == 0) {
                return 0;
            }
            if ((_northTile != 0 || _southTile != 0)
                && ((DAT_TileMapState
                            .LogicLayer[DAT_ViewportRenderState.translationMatrix[_originY].addXgetTile + _originX - 1]
                        & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0
                    || (DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.translationMatrix[_originY].addXgetTile
                            + _originX + 1]
                           & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0)) {
                _southTile = 0;
                _northTile = 0;
            }
            if ((_westTile != 0 || _eastTile != 0)
                && ((DAT_TileMapState
                            .LogicLayer[DAT_ViewportRenderState.translationMatrix[_originY - 1].addXgetTile + _originX]
                        & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0
                    || (DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.translationMatrix[_originY + 1].addXgetTile
                            + _originX]
                           & LogicHelpers::L_WALL_OR_GATEHOUSE)
                        == 0)) {
                _eastTile = 0;
                _westTile = 0;
            }
            if (_northTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData.northTileCheckOffsets[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData.northTileCheckOffsets[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState.validTiles[_checkX + _checkY * MC_MAP_XY_LIMIT] == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData.northTileCheckOffsets[i].x + _originX;
                    if ((DAT_TileMapState.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _northTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[_checkTile]].buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _northTile = 0;
                        break;
                    }
                }
            }
            if (_eastTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData.eastTileCheckOffsets[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData.eastTileCheckOffsets[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState.validTiles[_checkX + _checkY * MC_MAP_XY_LIMIT] == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData.eastTileCheckOffsets[i].x + _originX;
                    if ((DAT_TileMapState.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _eastTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[_checkTile]].buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _eastTile = 0;
                        break;
                    }
                }
            }
            if (_southTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData.southTileCheckOffsets[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData.southTileCheckOffsets[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState.validTiles[_checkX + _checkY * MC_MAP_XY_LIMIT] == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData.southTileCheckOffsets[i].x + _originX;
                    if ((DAT_TileMapState.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _southTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[_checkTile]].buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _southTile = 0;
                        break;
                    }
                }
            }
            if (_westTile != 0) {
                for (int i = 0; i < 9; ++i) {
                    uint _checkX = DAT_UnitPropertiesDefinedData.westTileCheckOffsets[i].x + _originX;
                    uint _checkY = DAT_UnitPropertiesDefinedData.westTileCheckOffsets[i].y + _originY;
                    if (_checkX > MC_MAP_XY_LIMIT_INCLUSIVE || _checkY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                        continue;
                    }
                    if (DAT_ViewportRenderState.validTiles[_checkX + _checkY * MC_MAP_XY_LIMIT] == 0) {
                        continue;
                    }
                    int _checkTile = DAT_ViewportRenderState.translationMatrix[_checkY].addXgetTile
                        + DAT_UnitPropertiesDefinedData.westTileCheckOffsets[i].x + _originX;
                    if ((DAT_TileMapState.LogicLayer[_checkTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        _westTile = 0;
                        break;
                    }
                    if ((DAT_TileMapState.LogicLayer[_checkTile]
                            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                                | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                                | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk
                                | LogicHelpers::L_FARM_FIELD_HOP | LogicHelpers::L_FARM_FIELD_DAIRY
                                | LogicHelpers::L_MOAT))
                            != 0
                        || (DAT_TileMapState.BuildingLayer[_checkTile] != 0
                            && DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[_checkTile]].buildingType
                                != OpenSHC::Map::Buildings::BT_KILLINGPIT)) {
                        _westTile = 0;
                        break;
                    }
                }
            }
            uint _closestTile = 0;
            int _closestDistance = 100000;
            int _unitY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_UnitsState.units[unitID].tile];
            int _unitX
                = DAT_UnitsState.units[unitID].tile - DAT_ViewportRenderState.translationMatrix[_unitY].addXgetTile;
            if (_northTile != 0) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(_northTile
                        - DAT_ViewportRenderState
                            .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_northTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_northTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState.distanceHigh < _closestDistance) {
                    _closestTile = _northTile;
                    _closestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                }
            }
            if (_southTile != 0) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(_southTile
                        - DAT_ViewportRenderState
                            .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_southTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_southTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState.distanceHigh < _closestDistance) {
                    _closestTile = _southTile;
                    _closestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                }
            }
            if (_eastTile != 0) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(_eastTile
                        - DAT_ViewportRenderState
                            .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_eastTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_eastTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState.distanceHigh < _closestDistance) {
                    _closestTile = _eastTile;
                    _closestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                }
            }
            if (_westTile != 0) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(_westTile
                        - DAT_ViewportRenderState
                            .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_westTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_westTile], _unitX, _unitY);
                if (DAT_DirectionAlgorithmState.distanceHigh < _closestDistance) {
                    _closestTile = _westTile;
                    _closestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                }
            }
            return _closestTile;
        }

    }
}
}
