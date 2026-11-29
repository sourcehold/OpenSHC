#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x0054C4F0
        int UnitsState::handleUnitMovementWhenTargetingBuildings(int unitID)
        {
            int _directionStep = 1;
            int _targetedBuildingTile = this->units[unitID].targetedBuildingTile;
            if (_targetedBuildingTile == 0) {
                return 0;
            }
            if ((DAT_TileMapState::instance.LogicLayer[_targetedBuildingTile] & LogicHelpers::L_WALL_OR_GATEHOUSE)
                != 0) {
                _directionStep = 2;
            }
            uint _buildingTile = 0;
            int _directionOfBuilding = 0;
            for (; _directionOfBuilding < 8; _directionOfBuilding += _directionStep) {
                _buildingTile
                    = DAT_TileMapState::instance.directionTranslationMatrix[this->units[unitID].y][_directionOfBuilding]
                    + this->units[unitID].tile;
                if (_buildingTile == _targetedBuildingTile) {
                    break;
                }
            }
            if (_directionOfBuilding >= 8) {
                return 0;
            }
            uint _isDefensiveStructure
                = DAT_TileMapState::instance.LogicLayer[_buildingTile] & LogicHelpers::L_WALL_OR_GATEHOUSE;
            if (_isDefensiveStructure != 0) {
            } else if ((DAT_TileMapState::instance.LogicLayer[_buildingTile] & LogicHelpers::L_MOAT) != 0) {
            } else if (DAT_TileMapState::instance.BuildingLayer[_buildingTile] != 0) {
            } else {
                return -1;
            }
            if (MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::ifAnyUnitOnSameTileIsLadder, this)(
                    this->units[unitID].tile)) {
                if (_isDefensiveStructure != 0) {
                    MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::setDestinationNearTargetedBuilding,
                        DAT_UnitsState::ptr)(unitID, 0);
                    return 0;
                }
            } else {
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState, this)(unitID);
                if (this->units[unitID].movementRelated >= 8) {
                    this->units[unitID].destinationX_2Unk = this->units[unitID].x;
                    this->units[unitID].destinationY_2Unk = this->units[unitID].y;
                    return 1;
                }
            }
            return 0;
        }

    }
}
}
