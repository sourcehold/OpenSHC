#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitInstructionType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0054ABD0
        // FUNCTION: STRONGHOLDCRUSADER 0x0054A7B0
        dword UnitsState::findNearestEnemyAndHeadTowardsIt(int unitID)
        {
            int _playerID = this->units[unitID].owner;
            int _minDistance = 100000;
            int _microX = this->units[unitID].microXPosition;
            int _microY = this->units[unitID].microYPosition;
            int _chosenRawDistance = 0;
            int _bestScore = 100000;
            int _foundEnemyID = 0;
            int _visionDivisor = 1;
            dword _area = DAT_TileMapState.PathConnectionLayer[this->units[unitID].tile];
            this->assassinNearestEnemyDistance = 100000;
            BOOLEnum _skipStanceSearch = FALSE;
            int _stanceBasedRange = 0;
            int _isRallying = 0;
            if (this->units[unitID].SA != 0
                || (this->units[unitID].chasedEnemyUnitID != 0
                    && this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION)) {
                int const _tribeID = this->units[unitID].tribeID;
                if (_tribeID != 0) {
                    _isRallying = DAT_TribesState.tribes[_tribeID].rallyMode;
                    switch (DAT_TribesState.tribes[_tribeID].unitStance) {
                    case OpenSHC::Map::Units::Behavior::USE_DEFENSIVE:
                        _stanceBasedRange = MCHR_DEFENSIVE;
                        break;
                    case OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE:
                        _stanceBasedRange = MCHR_AGGRESSIVE;
                        break;
                    }
                }
            }
            if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT) {
                _skipStanceSearch = TRUE;
                switch (this->units[unitID].unitType) {
                case OpenSHC::Map::Units::UT_TUNNELER:
                case OpenSHC::Map::Units::UT_E_SPEAR:
                case OpenSHC::Map::Units::UT_E_PIKE:
                case OpenSHC::Map::Units::UT_E_MACE:
                case OpenSHC::Map::Units::UT_E_SWORD:
                case OpenSHC::Map::Units::UT_E_KNIGHT:
                case OpenSHC::Map::Units::UT_E_MONK:
                case OpenSHC::Map::Units::UT_LORD:
                case OpenSHC::Map::Units::UT_A_SLAVE:
                case OpenSHC::Map::Units::UT_A_ASSASSIN:
                case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                    _skipStanceSearch = FALSE;
                    int const _unitTribeID = this->units[unitID].tribeID;
                    if (_unitTribeID != 0) {
                        int _tribeUnitID = DAT_TribesState.tribes[_unitTribeID].attackTargetUnitID;
                        if (_tribeUnitID != 0
                            && this->units[_tribeUnitID].uid == DAT_TribesState.tribes[_unitTribeID].attackTargetUID) {
                            _skipStanceSearch = TRUE;
                            break;
                        }
                    }
                    this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                }
            } else if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND) {
                switch (this->units[unitID].unitType) {
                case OpenSHC::Map::Units::UT_E_SPEAR:
                case OpenSHC::Map::Units::UT_E_PIKE:
                case OpenSHC::Map::Units::UT_E_MACE:
                case OpenSHC::Map::Units::UT_E_SWORD:
                case OpenSHC::Map::Units::UT_E_KNIGHT:
                case OpenSHC::Map::Units::UT_E_MONK:
                case OpenSHC::Map::Units::UT_A_SLAVE:
                case OpenSHC::Map::Units::UT_A_ASSASSIN:
                case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                    if (this->units[unitID].lookForEnemy >= 0
                        && this->units[unitID].state.generic != OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                        if (this->units[unitID].attackAtTileX == this->units[unitID].x
                            && this->units[unitID].attackAtTileY == this->units[unitID].y) {
                            this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NONE;
                            break;
                        }
                        this->units[unitID].plannedDestinationY = this->units[unitID].attackAtTileY;
                        this->units[unitID].plannedDestinationX = this->units[unitID].attackAtTileX;
                        this->setDestinationForUnit(
                            unitID, this->units[unitID].attackAtTileX, this->units[unitID].attackAtTileY, 0);
                        int _lookAhead = -(this->units[unitID].totalSizeOfPathPlan / 2);
                        this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                        if (_lookAhead >= ESPA_MINIMUM) {
                            _lookAhead = ESPA_MINIMUM;
                        }
                        this->units[unitID].lookForEnemy = _lookAhead;
                    }
                    _skipStanceSearch = TRUE;
                }
            }
            if (DAT_UnitsState.units[unitID].isSelectable_OR_matchTime == 0) {
                _skipStanceSearch = TRUE;
            }
            if (DAT_GameState.playerDataArray[_playerID].enemies < EVSC_FEW_ENEMIES_BELOW) {
                _visionDivisor = EVSC_FEW_ENEMIES_DIVISOR;
            } else if (DAT_GameState.playerDataArray[_playerID].enemies < EVSC_SOME_ENEMIES_BELOW) {
                _visionDivisor = EVSC_SOME_ENEMIES_DIVISOR;
            }
            for (int _enemyIndex = 0; _enemyIndex < DAT_GameState.playerDataArray[_playerID].enemies; ++_enemyIndex) {
                int _enemyUnitID = DAT_GameState.playerDataArray[_playerID].enemyIDArray[_enemyIndex];
                int _distanceX;
                if (_microX > this->units[_enemyUnitID].microXPosition) {
                    _distanceX = _microX - this->units[_enemyUnitID].microXPosition;
                } else {
                    _distanceX = this->units[_enemyUnitID].microXPosition - _microX;
                }
                int _distanceY;
                if (_microY > this->units[_enemyUnitID].microYPosition) {
                    _distanceY = _microY - this->units[_enemyUnitID].microYPosition;
                } else {
                    _distanceY = this->units[_enemyUnitID].microYPosition - _microY;
                }
                int _score;
                if (_distanceX < _distanceY) {
                    /* pythagorean approximation */
                    _score = (((_distanceX * 2) / 5) * _distanceX) / _distanceY + _distanceY;
                } else if (_distanceX != 0) {
                    _score = (((_distanceY * 2) / 5) * _distanceY) / _distanceX + _distanceX;
                } else {
                    /* fixme: bug: I think this needs to be set not to 0 but to _distanceY */
                    _score = 0;
                }
                if (_score < _minDistance) {
                    _minDistance = _score;
                }
                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN
                    && this->units[_enemyUnitID].isSelectable_OR_matchTime != 0
                    && _score < this->assassinNearestEnemyDistance) {
                    this->assassinNearestEnemyDistance = _score;
                }
                if (_skipStanceSearch || _stanceBasedRange == 0 || this->units[unitID].lookForEnemy < 0) {
                    continue;
                }
                if (this->units[unitID].savedDestinationX != 0 && _isRallying == 0
                    && _stanceBasedRange == MCHR_DEFENSIVE) {
                    // x is written out: a local for it turns the operands of every [unit offset + this] address round
                    int const _savedY = this->units[unitID].savedDestinationY * 8;
                    int _savedDistanceX;
                    if (this->units[_enemyUnitID].microXPosition > this->units[unitID].savedDestinationX * 8) {
                        _savedDistanceX
                            = this->units[_enemyUnitID].microXPosition - this->units[unitID].savedDestinationX * 8;
                    } else {
                        _savedDistanceX
                            = this->units[unitID].savedDestinationX * 8 - this->units[_enemyUnitID].microXPosition;
                    }
                    int _savedDistanceY;
                    if (this->units[_enemyUnitID].microYPosition > _savedY) {
                        _savedDistanceY = this->units[_enemyUnitID].microYPosition - _savedY;
                    } else {
                        _savedDistanceY = _savedY - this->units[_enemyUnitID].microYPosition;
                    }
                    if (_savedDistanceX >= _savedDistanceY) {
                        _score = _savedDistanceX;
                    } else {
                        _score = _savedDistanceY;
                    }
                }
                if (_score > _stanceBasedRange) {
                    continue;
                }
                if (this->units[_enemyUnitID].uid
                    != DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList[_playerID][_enemyIndex]) {
                    continue;
                }
                int _rawDistance = _score;
                _score
                    += DAT_UnitPropertiesDefinedData.UnitVisionBonus[(this->units[unitID].fixedRng + _enemyUnitID) % 10]
                    / _visionDivisor;
                if (this->units[_enemyUnitID].state.generic == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                    _score = (this->units[_enemyUnitID].attackedBy * MTSC_PER_ATTACKER + _score)
                        * MTSC_FIGHTING_MULTIPLIER;
                    if (this->units[_enemyUnitID].attackedBy > MTSC_MAX_ATTACKERS) {
                        continue;
                    }
                }
                if (this->units[_enemyUnitID].huntedBy > 1) {
                    _score += this->units[_enemyUnitID].huntedBy * MTSC_PER_HUNTER;
                    if (this->units[_enemyUnitID].huntedBy >= MTSC_MAX_HUNTERS
                        && this->units[unitID].chasedEnemyUnitID != _enemyUnitID) {
                        continue;
                    }
                }
                if (this->units[_enemyUnitID].isStalked != 0
                    && this->units[_enemyUnitID].unitType != OpenSHC::Map::Units::UT_LIONSHWOLF
                    && this->units[_enemyUnitID].unitType != OpenSHC::Map::Units::UT_CAGEDOG) {
                    continue;
                }
                switch (this->units[_enemyUnitID].unitType) {
                case OpenSHC::Map::Units::UT_LORD:
                    _score /= MTSC_LORD_DIVISOR;
                    break;
                case OpenSHC::Map::Units::UT_E_ENGINEER:
                case OpenSHC::Map::Units::UT_S_CATAPULT:
                case OpenSHC::Map::Units::UT_S_TREBUCHET:
                case OpenSHC::Map::Units::UT_S_MANGONEL:
                case OpenSHC::Map::Units::UT_S_TOWER:
                case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                case OpenSHC::Map::Units::UT_S_SHIELD:
                case OpenSHC::Map::Units::UT_S_BALLISTA:
                case OpenSHC::Map::Units::UT_S_FBALLISTA:
                    _score += MTSC_SIEGE_PENALTY;
                    break;
                case OpenSHC::Map::Units::UT_E_SPEAR:
                case OpenSHC::Map::Units::UT_E_PIKE:
                case OpenSHC::Map::Units::UT_E_MACE:
                case OpenSHC::Map::Units::UT_E_SWORD:
                case OpenSHC::Map::Units::UT_E_KNIGHT:
                case OpenSHC::Map::Units::UT_E_LADDER:
                case OpenSHC::Map::Units::UT_E_MONK:
                case OpenSHC::Map::Units::UT_A_SLAVE:
                case OpenSHC::Map::Units::UT_A_SLINGER:
                case OpenSHC::Map::Units::UT_A_ASSASSIN:
                case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                    _score = _score * MTSC_MELEE_FACTOR + MTSC_MELEE_BIAS;
                    break;
                case OpenSHC::Map::Units::UT_E_ARCHER:
                case OpenSHC::Map::Units::UT_E_XBOW:
                case OpenSHC::Map::Units::UT_A_ARCHER:
                case OpenSHC::Map::Units::UT_A_HARCHER:
                case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                    break;
                case OpenSHC::Map::Units::UT_PEASANT:
                    _score = _score * MTSC_PEASANT_FACTOR + MTSC_PEASANT_BIAS;
                    break;
                default:
                    _score = _score * MTSC_OTHER_FACTOR + MTSC_OTHER_BIAS;
                    break;
                }
                if (this->units[unitID].chasedEnemyUnitID == _enemyUnitID) {
                    _score /= MTSC_CHASED_DIVISOR;
                }
                if (_score >= _bestScore) {
                    continue;
                }
                int const _enemyTile = this->units[_enemyUnitID].tile;
                int const _enemyY = this->units[_enemyUnitID].y;
                int _enemyTotalHeight
                    = this->units[_enemyUnitID].buildingHeight + this->units[_enemyUnitID].terrainOrClimbHeight;
                int _bestApproachDirection = -1;
                int _bestApproachDistance = 10000;
                for (int _direction = 0; _direction < 8; ++_direction) {
                    int _approachTile
                        = DAT_TileMapState.directionTranslationMatrix[_enemyY][DAT_UnitPropertiesDefinedData
                                  .field_0x11cb4[_direction]]
                        + _enemyTile;
                    if (DAT_TileMapState.UnitLayer[_approachTile] != 0) {
                        continue;
                    }
                    uint _tileHeight = DAT_TileMapState.getTotalHeightAtTile(_approachTile);
                    if (_enemyTotalHeight >= (int)(_tileHeight + MLRH_APPROACH_MAX_HEIGHT_DIFFERENCE)) {
                        continue;
                    }
                    if (_enemyTotalHeight <= (int)(_tileHeight - MLRH_APPROACH_MAX_HEIGHT_DIFFERENCE)) {
                        continue;
                    }
                    int _approachY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_approachTile];
                    int _approachX = _approachTile - DAT_ViewportRenderState.translationMatrix[_approachY].addXgetTile;
                    _approachX <<= 3;
                    _approachY <<= 3;
                    int _approachDistanceX;
                    if (_microX > _approachX) {
                        _approachDistanceX = _microX - _approachX;
                    } else {
                        _approachDistanceX = _approachX - _microX;
                    }
                    int _approachDistance;
                    if (_microY > _approachY) {
                        _approachDistance = _microY - _approachY;
                    } else {
                        _approachDistance = _approachY - _microY;
                    }
                    if (_approachDistanceX >= _approachDistance) {
                        _approachDistance = _approachDistanceX;
                    }
                    if (_approachDistance < _bestApproachDistance) {
                        _bestApproachDistance = _approachDistance;
                        _bestApproachDirection = _direction;
                    }
                }
                if (_bestApproachDirection >= 0) {
                    _bestScore = _score;
                    _chosenRawDistance = _rawDistance;
                    _foundEnemyID = _enemyUnitID;
                }
            }
            BOOLEnum _restoreSavedDestination = FALSE;
            if (_stanceBasedRange == 0 || this->units[unitID].lookForEnemy >= 0) {
                if (_stanceBasedRange != 0 && !_skipStanceSearch) {
                    BOOLEnum _headsForEnemy = FALSE;
                    if (_foundEnemyID != 0) {
                        dword _enemyArea = DAT_TileMapState.PathConnectionLayer[this->units[_foundEnemyID].tile];
                        if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                this->units[unitID].owner, _area, _enemyArea, this->units[unitID].unitCanClimb)
                            != 0) {
                            _headsForEnemy = TRUE;
                            this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                            // Match-driven: two tests that fall away (three identical arms); extra uses at register
                            // colouring
                            if (_foundEnemyID > 12345678) {
                                this->units[unitID].animationCycleNumber = 0;
                            } else if (_foundEnemyID > 87654321) {
                                this->units[unitID].animationCycleNumber = 0;
                            } else {
                                this->units[unitID].animationCycleNumber = 0;
                            }
                            if (this->units[unitID].savedDestinationX == 0) {
                                this->units[unitID].savedDestinationX = this->units[unitID].requestedDestinationX;
                                this->units[unitID].savedDestinationY = this->units[unitID].requestedDestinationY;
                            }
                            DAT_TileMapState.findNearestValidDigTileNearTarget(this->units[unitID].x,
                                this->units[unitID].y, this->units[_foundEnemyID].x, this->units[_foundEnemyID].y);
                            this->setDestinationForUnit(unitID, DAT_TileMapState.destinationNearTargetX,
                                DAT_TileMapState.destinationNearTargetY, 0);
                            int _lookAhead = ESPA_CHASE_BASE - _chosenRawDistance;
                            this->units[unitID].moveDelay = 0;
                            if (_lookAhead >= ESPA_MINIMUM) {
                                _lookAhead = ESPA_MINIMUM;
                            }
                            this->units[unitID].lookForEnemy = _lookAhead;
                            if (this->units[unitID].chasedEnemyUnitID != _foundEnemyID) {
                                this->units[unitID].chasedEnemyUnitID = _foundEnemyID;
                                ++this->units[_foundEnemyID].huntedBy;
                            }
                        }
                    }
                    if (!_headsForEnemy) {
                        this->units[unitID].lookForEnemy = ESPA_UNREACHABLE;
                        this->units[unitID].chasedEnemyUnitID = 0;
                        _restoreSavedDestination = TRUE;
                    }
                } else if (this->units[unitID].lookForEnemy == 0) {
                    this->units[unitID].chasedEnemyUnitID = 0;
                    if (this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                        _restoreSavedDestination = TRUE;
                    }
                }
            }
            if (_restoreSavedDestination && this->units[unitID].savedDestinationX != 0) {
                this->setDestinationForUnit(
                    unitID, this->units[unitID].savedDestinationX, this->units[unitID].savedDestinationY, 0);
                this->units[unitID].moveDelay = 0;
                this->units[unitID].savedDestinationY = 0;
                this->units[unitID].savedDestinationX = 0;
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            }
            if (_minDistance > 32000) {
                _minDistance = 32000;
            }
            return _minDistance;
        }

    }
}
}
