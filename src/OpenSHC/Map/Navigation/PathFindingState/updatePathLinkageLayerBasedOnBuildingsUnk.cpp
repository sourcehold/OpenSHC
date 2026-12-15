#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Buildings::BuildingTypeShort;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_BUILDING;
        using OpenSHC::Map::LogicHelpers::L_CLIMBABLE;
        using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
        using OpenSHC::Map::LogicHelpers::L_FORD;
        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::LogicHelpers::L_MOAT;
        using OpenSHC::Map::LogicHelpers::L_RIVER;
        using OpenSHC::Map::LogicHelpers::L_ROCKY;
        using OpenSHC::Map::LogicHelpers::L_SEA;
        using OpenSHC::Map::LogicHelpers::L_STAIRS;
        using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
        using OpenSHC::Map::LogicHelpers::L_TREE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // tiles that never link to their neighbours
        static uint const IMPASSABLE_LOGIC = L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
            | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT;

        // FUNCTION: STRONGHOLDCRUSADER 0x004999C0
        BOOLEnum PathFindingState::updatePathLinkageLayerBasedOnBuildingsUnk(int yUnk, int tile)
        {
            uint _logic = DAT_TileMapState::instance.LogicLayer[tile];
            uint _height = DAT_TileMapState::instance.HeightLayer[tile];
            int const _building = DAT_TileMapState::instance.BuildingLayer[tile];
            int _minHeight = _height - 16;
            uint _maxHeight = _height + 16;
            BOOLEnum _result = FALSE;
            if ((_logic & L_KEEP_NON_MANOR_HOUSE) != 0) {
                _height
                    += MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                        DAT_BuildingsState::ptr)(_building);
                _minHeight = _height - 16;
                _maxHeight = _height + 16;
            }
            if (_building != 0) {
                if (DAT_BuildingDefinedData::instance
                        .BuildingIsGateHouseArray[(short)DAT_BuildingsState::instance.buildings[_building].buildingType]
                    != 0) {
                    _result = TRUE;
                }
                if (DAT_BuildingDefinedData::instance
                        .BuildingIsKeepArray[(short)DAT_BuildingsState::instance.buildings[_building].buildingType]
                    != 0) {
                    _result = TRUE;
                }
            }
            // the four flags are zeroed before _kind, the order the original sets them in
            BOOLEnum _onKeep = FALSE;
            BOOLEnum _onStairs = FALSE;
            BOOLEnum _onWall = FALSE;
            BOOLEnum _onOpenGround = FALSE;
            int _kind = 0;
            byte _linkageResult = 0;
            byte _blocked = 0;
            DAT_TileMapState::instance.PathLinkageLayer[tile] = 0;
            // classify the tile itself
            if ((_logic & L_CLIMBABLE) == 0) {
                if ((_logic & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    _onKeep = TRUE;
                    _kind = 1;
                } else if ((_logic & L_STOCKPILEUnk) != 0) {
                    _onOpenGround = TRUE;
                } else if ((_logic & L_FORD) != 0) {
                    _onOpenGround = TRUE;
                } else if ((_logic & L_STAIRS) != 0) {
                    _onStairs = TRUE;
                } else if ((_logic & L_CRENEL_VARIATIONUnk) != 0) {
                    return _result;
                } else if ((_logic & L_WALL_OR_GATEHOUSE) != 0) {
                    _onWall = TRUE;
                    if (DAT_TileMapState::instance.BuildingLayer[tile] != 0) {
                        _kind = 2;
                    }
                } else if ((_logic & IMPASSABLE_LOGIC) != 0) {
                    return _result;
                } else {
                    _onOpenGround = TRUE;
                }
            }
            uint _neighbourLogic[CD_UPPER_LIMIT];
            for (int _direction = 0; _direction < CD_UPPER_LIMIT; ++_direction) {
                int _tile = DAT_TileMapState::instance.directionTranslationMatrix[yUnk][_direction] + tile;
                _logic = DAT_TileMapState::instance.LogicLayer[_tile];
                _neighbourLogic[_direction] = _logic;
                // which neighbours can be linked at all; structures count into _blocked for the corner checks below
                if ((_logic & L_FORD) == 0) {
                    if ((_logic & L_STAIRS) != 0) {
                        if (_kind == 1) {
                            continue;
                        }
                        if ((char)DAT_TileMapState::instance.DamageLayer[_tile] > 20) {
                            continue;
                        }
                    } else if ((_logic & L_STOCKPILEUnk) != 0) {
                        if (_onKeep) {
                            continue;
                        }
                        if ((_logic & L_BUILDING) != 0 && DAT_TileMapState::instance.BuildingLayer[_tile] != 0) {
                            continue;
                        }
                    } else if ((_logic & L_BUILDING) != 0) {
                        if (DAT_BuildingDefinedData::instance.field_0x1774[(short)DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[_tile]]
                                    .buildingType]
                            != FALSE) {
                            _blocked += DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction];
                        }
                        continue;
                    } else if ((_logic & L_KEEP_NON_MANOR_HOUSE) != 0) {
                        _blocked += DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction];
                    } else if ((_logic & L_CRENEL_VARIATIONUnk) != 0) {
                        _blocked += DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction];
                        continue;
                    } else if ((_logic & L_WALL_OR_GATEHOUSE) != 0) {
                        _blocked += DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction];
                    } else if ((_logic & (L_BORDER | L_BORDER_EDGE)) != 0) {
                        _blocked += DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction];
                        continue;
                    } else if ((_logic & IMPASSABLE_LOGIC) != 0) {
                        continue;
                    }
                }
                // damaged gates and walls do not link, and neither do heights more than 16 apart
                if ((_logic & L_KEEP_NON_MANOR_HOUSE) != 0) {
                    if (!_onKeep) {
                        if (!_onWall) {
                            continue;
                        }
                        if ((char)DAT_TileMapState::instance.DamageLayer[tile] > 20) {
                            continue;
                        }
                    }
                } else if ((_logic & L_WALL_OR_GATEHOUSE) != 0 && _kind != 0) {
                    if ((char)DAT_TileMapState::instance.DamageLayer[_tile] > 20) {
                        continue;
                    }
                } else if ((_onWall || _onStairs) && (_logic & L_WALL_OR_GATEHOUSE) != 0
                    && DAT_TileMapState::instance.BuildingLayer[_tile] != 0) {
                    if ((char)DAT_TileMapState::instance.DamageLayer[tile] > 20) {
                        continue;
                    }
                } else {
                    _logic = (uint)DAT_TileMapState::instance.HeightLayer[_tile];
                    if ((int)_logic < _minHeight) {
                        continue;
                    }
                    if ((int)_logic > (int)_maxHeight) {
                        continue;
                    }
                }
                _linkageResult |= DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction];
            }
            // linkage bits: 0x01 N, 0x02 NE, 0x04 E, 0x08 SE, 0x10 S, 0x20 SW, 0x40 W, 0x80 NW; a diagonal is
            // unlinked when both cardinal neighbours beside it are blocked
            if (_onOpenGround) {
                if ((_linkageResult & 1) == 0 && (_blocked & 1) != 0) {
                    if ((_linkageResult & 4) == 0 && (_blocked & 4) != 0) {
                        _linkageResult &= 0xfd;
                    }
                    if ((_linkageResult & 0x40) == 0 && (_blocked & 0x40) != 0) {
                        _linkageResult &= 0x7f;
                    }
                }
                if ((_linkageResult & 0x10) == 0 && (_blocked & 0x10) != 0) {
                    if ((_linkageResult & 4) == 0 && (_blocked & 4) != 0) {
                        _linkageResult &= 0xf7;
                    }
                    if ((_linkageResult & 0x40) == 0 && (_blocked & 0x40) != 0) {
                        _linkageResult &= 0xdf;
                    }
                }
            } else {
                if ((_neighbourLogic[0] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[2] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[1] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) == 0
                    && (_neighbourLogic[1] & L_STOCKPILEUnk) == 0 && (_neighbourLogic[0] & L_STAIRS) == 0
                    && (_neighbourLogic[2] & L_STAIRS) == 0) {
                    _linkageResult &= 0xfd;
                }
                if ((_neighbourLogic[0] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[6] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[7] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) == 0
                    && (_neighbourLogic[7] & L_STOCKPILEUnk) == 0 && (_neighbourLogic[0] & L_STAIRS) == 0
                    && (_neighbourLogic[6] & L_STAIRS) == 0) {
                    _linkageResult &= 0x7f;
                }
                if ((_neighbourLogic[4] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[2] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[3] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) == 0
                    && (_neighbourLogic[3] & L_STOCKPILEUnk) == 0 && (_neighbourLogic[4] & L_STAIRS) == 0
                    && (_neighbourLogic[2] & L_STAIRS) == 0) {
                    _linkageResult &= 0xf7;
                }
                if ((_neighbourLogic[4] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[6] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) != 0
                    && (_neighbourLogic[5] & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE)) == 0
                    && (_neighbourLogic[5] & L_STOCKPILEUnk) == 0 && (_neighbourLogic[4] & L_STAIRS) == 0
                    && (_neighbourLogic[6] & L_STAIRS) == 0) {
                    _linkageResult &= 0xdf;
                }
            }
            DAT_TileMapState::instance.PathLinkageLayer[tile] = _linkageResult;
            return _result;
        }

    }
}
}
