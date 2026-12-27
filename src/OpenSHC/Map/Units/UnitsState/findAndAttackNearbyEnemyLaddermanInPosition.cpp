#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00533A50
        // FUNCTION: STRONGHOLDCRUSADER 0x00533630
        BOOLEnum UnitsState::findAndAttackNearbyEnemyLaddermanInPosition(int unitID)
        {
            int _owner = this->units[unitID].owner;
            int _unitX = this->units[unitID].x;
            int _unitY = this->units[unitID].y;
            int _tile = this->units[unitID].tile;
            int _bestEnemyUnitID = 0;
            int _minDistance = 1000;
            dword _areaOfUnit = DAT_TileMapState.PathConnectionLayer[_tile];
            if ((DAT_TileMapState.LogicLayer[_tile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                for (int i = 0; i < DAT_GameState.playerDataArray[_owner].enemies; ++i) {
                    int _enemyUnitID = DAT_GameState.playerDataArray[_owner].enemyIDArray[i];
                    if (this->units[_enemyUnitID].unitType != OpenSHC::Map::Units::UT_E_LADDER) {
                        continue;
                    }
                    if (this->units[_enemyUnitID].state.ladderman != OpenSHC::Map::Units::States::USLD_HOLDING_LADDER) {
                        continue;
                    }
                    if (!DAT_PathFindingState.isUsableClimbWithinArea(
                            _areaOfUnit, this->units[_enemyUnitID].wallDataID)) {
                        continue;
                    }
                    DAT_PathFindingState.findPositionForGivenClimbArea(
                        _areaOfUnit, this->units[_enemyUnitID].x, this->units[_enemyUnitID].y);
                    int _distanceX;
                    if (_unitX > DAT_PathFindingState.climbX) {
                        _distanceX = _unitX - DAT_PathFindingState.climbX;
                    } else {
                        _distanceX = DAT_PathFindingState.climbX - _unitX;
                    }
                    int _distanceY;
                    if (_unitY > DAT_PathFindingState.climbY) {
                        _distanceY = _unitY - DAT_PathFindingState.climbY;
                    } else {
                        _distanceY = DAT_PathFindingState.climbY - _unitY;
                    }
                    if (_distanceX < _distanceY) {
                        /* stores the largest distance into _distanceX */
                        _distanceX = _distanceY;
                    }
                    if (this->units[_enemyUnitID].targetedCountdown != 0) {
                        _distanceX += LDTG_ALREADY_TARGETED_PENALTY;
                    }
                    if (_distanceX < _minDistance) {
                        this->climbX2 = DAT_PathFindingState.climbX;
                        _minDistance = _distanceX;
                        _bestEnemyUnitID = _enemyUnitID;
                        this->climbY2 = DAT_PathFindingState.climbY;
                    }
                }
                if (_bestEnemyUnitID != 0) {
                    this->units[unitID].shootTargetedUnit = _bestEnemyUnitID;
                    this->units[unitID].targetUID = this->units[_bestEnemyUnitID].uid;
                    this->units[unitID].distanceToEnemyUnitLadders = _minDistance;
                    this->units[_bestEnemyUnitID].targetedCountdown = LDTG_TARGETED_TICKS;
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
