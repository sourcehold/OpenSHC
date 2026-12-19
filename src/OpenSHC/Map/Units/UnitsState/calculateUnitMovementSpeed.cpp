#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x0052F7E0
        void UnitsState::calculateUnitMovementSpeed(int unitID)
        {
            ++this->units[unitID].speedRecalcCounter;
            int _tile = this->units[unitID].tile;
            int _buildingID = DAT_TileMapState.BuildingLayer[_tile];
            uint _logicFlags = DAT_TileMapState.LogicLayer[_tile];
            if (this->units[unitID].gatePassageCountdown == 0) {
                if (_buildingID != 0
                    || (_logicFlags
                           & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_BUILDING
                               | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                        != 0) {
                    if ((this->units[unitID].speedRecalcCounter + unitID & 3) != 0) {
                        return;
                    }
                } else if ((this->units[unitID].speedRecalcCounter + unitID & 7) != 0) {
                    return;
                }
            }
            this->units[unitID].isMatchingSpeed = false;
            int _organismID = DAT_TileMapState.OrganismLayer[_tile];
            uint _isOnRoad = _logicFlags & LogicHelpers::L_CLIMBABLE;
            uint _isInMoat = _logicFlags & LogicHelpers::L_MARSH;
            uint _isFord = _logicFlags & LogicHelpers::L_FORD;
            int _tileHeight = DAT_TileMapState.HeightLayer[_tile];
            if (_organismID != 0 && _organismID < countof(DAT_LandscapeState.trees)) {
                DAT_LandscapeState.trees[_organismID].state = 3;
            }
            if (_isInMoat != 0 && (DAT_TileMapState.MacroLayer[_tile] & 0x3f) == 1) {
                _isInMoat = 0;
            }
            if ((DAT_TileMapState.LogicLayer[_tile] & LogicHelpers::L_MOAT) != 0) {
                _isInMoat = 1;
            }
            if (_isOnRoad != 0) {
                this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
            } else {
                short _unitHeight = this->units[unitID].terrainOrClimbHeight;
                if (_tileHeight > _unitHeight) {
                    int _heightDifference = _tileHeight - _unitHeight;
                    if (_heightDifference > 16) {
                        this->units[unitID].terrainOrClimbHeight = _tileHeight;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else if (_heightDifference >= 12) {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight + 4;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed + 5;
                        this->units[unitID].movementRunUpTime = 12;
                    } else if (_heightDifference >= 8) {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight + 4;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed + 4;
                        this->units[unitID].movementRunUpTime = 8;
                    } else if (_heightDifference >= 4) {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight + 3;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed + 3;
                    } else if (_heightDifference >= 2) {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight + 2;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed + 1;
                    } else {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight + 1;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    }
                } else if (_tileHeight < _unitHeight) {
                    int _heightDifference = _unitHeight - _tileHeight;
                    if (_heightDifference > 16) {
                        this->units[unitID].terrainOrClimbHeight = _tileHeight;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else if (_heightDifference >= 12) {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight - 4;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else if (_heightDifference >= 8) {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight - 3;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else if (_heightDifference >= 4) {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight - 2;
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else {
                        this->units[unitID].terrainOrClimbHeight = _unitHeight - 1;
                    }
                } else if (this->units[unitID].isSelectable_OR_matchTime == 0) {
                    this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                } else {
                    int _tribeID = this->units[unitID].tribeID;
                    this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    /* The original stores the own speed again in every branch that does not match the tribe. */
                    if (_tribeID <= 0) {
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else if (DAT_TribesState.tribes[_tribeID].unitType != OpenSHC::Map::Units::UT_NONE) {
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else if (DAT_TribesState.tribes[_tribeID].freeUnitSpeeds != 0) {
                        this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                    } else {
                        this->units[unitID].calculatedMovementSpeed = DAT_TribesState.tribes[_tribeID].movementSpeed;
                        if (this->units[unitID].calculatedMovementSpeed < this->units[unitID].movementSpeed) {
                            this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
                        }
                        this->units[unitID].isMatchingSpeed = true;
                    }
                }
            }
            if (_isInMoat != 0) {
                if ((char)this->units[unitID].negativeHeight < 24) {
                    this->units[unitID].negativeHeight += 4;
                }
                if ((char)this->units[unitID].negativeHeight < 5) {
                    this->units[unitID].calculatedMovementSpeed += 3;
                } else if ((char)this->units[unitID].negativeHeight < 10) {
                    this->units[unitID].calculatedMovementSpeed += 4;
                } else {
                    this->units[unitID].calculatedMovementSpeed += 6;
                }
            } else if (_isFord != 0) {
                if ((char)this->units[unitID].negativeHeight < 16) {
                    this->units[unitID].negativeHeight += 4;
                }
                this->units[unitID].calculatedMovementSpeed += 2;
            } else if (this->units[unitID].negativeHeight != 0) {
                this->units[unitID].negativeHeight -= 8;
                if ((char)this->units[unitID].negativeHeight < 0) {
                    this->units[unitID].negativeHeight = 0;
                }
                this->units[unitID].calculatedMovementSpeed += 3;
            }
            this->units[unitID].isOnKeep = 0;
            if ((DAT_TileMapState.LogicLayer[_tile] & LogicHelpers::L_PLAIN2_AND_PITCH) != 0) {
                DAT_TroopValueState.registerSpottedEnemyTile(_tile);
            }
            if (_buildingID == 0) {
                return;
            }
            if (DAT_BuildingsState.buildings[_buildingID].buildingType < OpenSHC::Map::Buildings::BT_STONEKEEP) {
                return;
            }
            if (DAT_BuildingsState.buildings[_buildingID].buildingType > OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                return;
            }
            int _owner = this->units[unitID].owner;
            this->units[unitID].isOnKeep = 1;
            if (DAT_BuildingsState.buildings[_buildingID].owner == _owner) {
                return;
            }
            if (this->units[unitID].dying != 0) {
                return;
            }
            if (this->units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                return;
            }
            if (_owner == 0) {
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[_owner] != -1) {
                return;
            }
            ++DAT_TroopValueState.attackInfo.enemyUnitsInsideCastleCount;
        }

    }
}
}
