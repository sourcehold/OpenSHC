#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00540460
        // FUNCTION: STRONGHOLDCRUSADER 0x00540040
        BOOLEnum UnitsState::ifOnADefensiveStructureSetDestinationInDirectionOfTarget(int unitID)
        {
            int _buildingID = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[unitID].tile];
            int _freeTileX = -1;
            int _freeTileY = -1;
            if (_buildingID == 0) {
                return FALSE;
            }
            switch (DAT_BuildingsState.buildings[_buildingID].buildingType) {
            case OpenSHC::Map::Buildings::BT_MANORHOUSE:
            case OpenSHC::Map::Buildings::BT_STONEKEEP:
            case OpenSHC::Map::Buildings::BT_STRONGHOLD:
            case OpenSHC::Map::Buildings::BT_KEEPFOUR:
            case OpenSHC::Map::Buildings::BT_KEEPFIVE:
            case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
            case OpenSHC::Map::Buildings::BT_WOODGATE1:
            case OpenSHC::Map::Buildings::BT_TOWER1:
            case OpenSHC::Map::Buildings::BT_TOWER2:
            case OpenSHC::Map::Buildings::BT_TOWER3:
            case OpenSHC::Map::Buildings::BT_TOWER4:
            case OpenSHC::Map::Buildings::BT_TOWER5:
                break;
            default:
                return FALSE;
            }
            int _targetX;
            int _targetY;
            if (DAT_UnitsState.units[unitID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH) {
                _targetX = DAT_TileMapState.pitchDitches[DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID].x;
                _targetY = DAT_TileMapState.pitchDitches[DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID].y;
            } else if (DAT_UnitsState.units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                _targetX = DAT_BuildingsState.buildings[DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID].x;
                _targetY = DAT_BuildingsState.buildings[DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID].y;
            } else if (DAT_UnitsState.units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND
                || DAT_UnitsState.units[unitID].shootTargetedUnit == -2) {
                _targetX = DAT_UnitsState.units[unitID].shootTargetMicroX / 8;
                _targetY = DAT_UnitsState.units[unitID].shootTargetMicroY / 8;
            } else {
                _targetX = DAT_UnitsState.units[DAT_UnitsState.units[unitID].shootTargetedUnit].x;
                _targetY = DAT_UnitsState.units[DAT_UnitsState.units[unitID].shootTargetedUnit].y;
            }
            DAT_PathFindingState.findClosestFreeTileNearUnitOnBuilding(
                _buildingID, unitID, _targetX, _targetY, &_freeTileX, &_freeTileY);
            if (DAT_UnitsState.units[unitID].x == _freeTileX && DAT_UnitsState.units[unitID].y == _freeTileY) {
                return FALSE;
            }
            DAT_UnitsState.setDestinationForUnit(unitID, _freeTileX, _freeTileY, 0);
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_REPOSITION_TO_SHOOT;
            return TRUE;
        }

    }
}
}
