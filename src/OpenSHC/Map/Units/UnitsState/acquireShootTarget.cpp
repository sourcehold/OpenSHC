#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::States::UnitState;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0054B0D0
        BOOLEnum UnitsState::acquireShootTarget(int unitID)

        {
            int _entityType;
            int _targetID;
            int _validTargetID = 0;
            int _bestScore = 100000;
            int _shotDistance = 0;
            int _bestUntargetedScore = 100000;
            int _unitPlayerID = this->units[unitID].owner;
            int _untargetedTargetID = 0;
            int _untargetedShotDistance = 0;
            int _microXUnit = this->units[unitID].microXPosition;
            int _microYUnit = this->units[unitID].microYPosition;
            int _unitTotalHeight = this->units[unitID].buildingHeight + this->units[unitID].terrainOrClimbHeight;
            switch (this->units[unitID].unitType) {
            case OpenSHC::Map::Units::UT_E_XBOW:
                _entityType = OpenSHC::Map::Entities::ET_CROSSBOWARROW;
                break;
            case OpenSHC::Map::Units::UT_A_SLINGER:
                _entityType = OpenSHC::Map::Entities::ET_SLINGER;
                break;
            case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                _entityType = OpenSHC::Map::Entities::ET_FIRETHROWER;
                break;
            case OpenSHC::Map::Units::UT_S_CATAPULT:
                _entityType = OpenSHC::Map::Entities::ET_CATAPULT;
                if ((this->units[unitID].stoneAmmunition <= 0)
                    && (this->units[unitID].targetingType != OpenSHC::Map::Units::UIT_THROW_COW)) {
                    this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                    return FALSE;
                }
                break;
            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                _entityType = OpenSHC::Map::Entities::ET_TREBUCHET;
                if ((this->units[unitID].stoneAmmunition <= 0)
                    && (this->units[unitID].targetingType != OpenSHC::Map::Units::UIT_THROW_COW)) {
                    this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                    return FALSE;
                }
                break;
            case OpenSHC::Map::Units::UT_S_MANGONEL:
                _entityType = OpenSHC::Map::Entities::ET_MANGONEL;
                break;
            case OpenSHC::Map::Units::UT_S_BALLISTA:
                _entityType = OpenSHC::Map::Entities::ET_BALLISTA;
                break;
            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                _entityType = OpenSHC::Map::Entities::ET_FIREBALLISTA;
                break;
            default:
                _entityType = OpenSHC::Map::Entities::ET_ARROW_AND_DEFAULT;
            }
            int _rangeSquared = DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[_entityType]
                * DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[_entityType];
            /*
              fetch attacking explicitness
             */

            if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT) {
                /*
                  if explicitness = 4 (user selected attack)...
                   fetch the targetedUnitID
                 */

                _targetID = this->units[unitID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                if (this->units[_targetID].uid
                        == this->units[unitID]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    && this->units[_targetID].dying == 0
                    && this->units[_targetID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                    && !MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::checkIfCitizenUnitIsAliveBasedOnState,
                        DAT_UnitsState::ptr)(_targetID)
                    && DAT_UnitsState::instance.units[_targetID].state.generic
                        != OpenSHC::Map::Units::States::US_UNKNOWN_117
                    && DAT_GameState::instance.mapAndTime.playerTeams[this->units[_targetID].owner]
                        != DAT_GameState::instance.mapAndTime.playerTeams[_unitPlayerID]) {
                    int const _yDifference = _microYUnit / 8 - this->units[_targetID].microYPosition / 8;
                    int const _xDifference = _microXUnit / 8 - this->units[_targetID].microXPosition / 8;
                    if (_xDifference * _xDifference + _yDifference * _yDifference > _rangeSquared) {
                        if (DAT_GameSynchronyState::instance
                                .currentPlayerFullIDArray[DAT_UnitsState::instance.units[unitID].owner]
                            != -1) {
                            return FALSE;
                        }
                    } else {
                        int const _shootDistanceScore = MACRO_CALL_MEMBER(
                            OpenSHC::Map::Entities::EntityState_Func::arrowShootingRelated, DAT_EntityState::ptr)(
                            _microXUnit, _microYUnit, _unitTotalHeight + 30, this->units[_targetID].microXPosition,
                            this->units[_targetID].microYPosition,
                            this->units[_targetID].buildingHeight + this->units[_targetID].terrainOrClimbHeight + 26);
                        if (_shootDistanceScore > 0
                            && this->units[unitID].unitType != OpenSHC::Map::Units::UT_S_MANGONEL
                            && this->units[unitID].unitType != OpenSHC::Map::Units::UT_S_BALLISTA) {
                            this->units[unitID].shootTargetedUnit = _targetID;
                            this->units[unitID].targetUID = this->units[_targetID].uid;
                            this->units[unitID].distanceToEnemyUnitLadders = _shootDistanceScore;
                            this->units[unitID].shootTargetMicroX = this->units[_targetID].microXPosition;
                            this->units[unitID].shootTargetMicroY = this->units[_targetID].microYPosition;
                            this->units[unitID].shootTargetZ = this->units[_targetID].terrainOrClimbHeight;
                            if (_shootDistanceScore > 100) {
                                this->units[unitID].jugglerCount = 0;
                            } else {
                                int const _targetTotalHeight = this->units[_targetID].buildingHeight
                                    + this->units[_targetID].terrainOrClimbHeight;
                                int const _shooterTotalHeight
                                    = this->units[unitID].buildingHeight + this->units[unitID].terrainOrClimbHeight;
                                // 1 when shooting down at the target, 0 when level with it, -1 when shooting up
                                if (_shooterTotalHeight > _targetTotalHeight + 70) {
                                    this->units[unitID].jugglerCount = 1;
                                } else if (_shooterTotalHeight >= _targetTotalHeight - 70) {
                                    this->units[unitID].jugglerCount = 0;
                                } else {
                                    this->units[unitID].jugglerCount = -1;
                                }
                            }
                            this->units[_targetID].field_0x39a = 1;
                            return TRUE;
                        }
                        if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_HUNTER) {
                            return FALSE;
                        }
                        /* no clear shot: aim at where the target stands */
                        this->units[unitID].shootTargetedUnit = -2;
                        this->units[unitID].shootTargetMicroX = this->units[_targetID].microXPosition;
                        this->units[unitID].shootTargetMicroY = this->units[_targetID].microYPosition;
                        this->units[unitID].shootTargetZ = this->units[_targetID].terrainOrClimbHeight;
                        return TRUE;
                    }
                }
                short const _savedDestinationX = this->units[unitID]._someX_2;
                this->units[unitID].targetedUnitID__OR__engineerMannedSiegeEngineRef = 0;
                this->units[unitID].shootTargetedUnit = 0;
                this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                if (_savedDestinationX != 0) {
                    MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::setDestinationForUnit, this)(
                        unitID, _savedDestinationX, this->units[unitID]._someY_2, 0);
                    this->units[unitID]._someX_2 = 0;
                    this->units[unitID]._someY_2 = 0;
                    this->units[unitID].moveDelay = 0;
                    this->units[unitID].targetedBuildingTile = 0;
                    this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                    return TRUE;
                }
            }
            if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH) {
                /*
                  get the workplace building id
                 */

                int _ditchID = this->units[unitID].targetID_OR_targetBuildingID;
                int _brazierEntityID;
                if (DAT_TileMapState::instance.pitchDitches[_ditchID].uid
                        == this->units[unitID]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    && (_brazierEntityID = MACRO_CALL_MEMBER(OpenSHC::Map::Entities::EntityState_Func::isBrazierNearby,
                            DAT_EntityState::ptr)(DAT_UnitsState::instance.units[unitID].x,
                            DAT_UnitsState::instance.units[unitID].y,
                            (DAT_UnitsState::instance.units[unitID].buildingHeight
                                + DAT_UnitsState::instance.units[unitID].terrainOrClimbHeight)),
                        _brazierEntityID != 0)) {
                    this->units[unitID].shootTargetMicroX = DAT_TileMapState::instance.pitchDitches[_ditchID].x * 8 + 4;
                    this->units[unitID].shootTargetMicroY = DAT_TileMapState::instance.pitchDitches[_ditchID].y * 8 + 4;
                    this->units[unitID].shootTargetZ
                        = DAT_TileMapState::instance
                              .HeightLayer[DAT_TileMapState::instance.pitchDitches[_ditchID].tile];
                    this->units[unitID].shootTargetedUnit = -1;
                    return TRUE;
                }
            } else if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                int _buildingID = this->units[unitID].targetID_OR_targetBuildingID;
                if (DAT_BuildingsState::instance.buildings[_buildingID].uid
                    == this->units[unitID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID) {
                    this->units[unitID].shootTargetMicroX = DAT_BuildingsState::instance.buildings[_buildingID].x * 8
                        + ((int)(DAT_BuildingsState::instance.buildings[_buildingID].widthOrHeight * 8) / 2);
                    this->units[unitID].shootTargetMicroY = DAT_BuildingsState::instance.buildings[_buildingID].y * 8
                        + ((int)(DAT_BuildingsState::instance.buildings[_buildingID].widthOrHeight * 8) / 2);
                    this->units[unitID].shootTargetedUnit = -1;
                    this->units[unitID].shootTargetZ
                        = DAT_BuildingsState::instance.buildings[_buildingID].terrainHeightUnk;
                    return TRUE;
                }
            } else if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_WALL) {
                short _wallY = this->units[unitID].attackAtTileY;
                short _wallX = this->units[unitID].attackAtTileX;
                int _wallTile = DAT_ViewportRenderState::instance.translationMatrix[_wallY].addXgetTile + _wallX;
                BOOLEnum _tileIsValid = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                    DAT_ViewportRenderState::ptr)(_wallX, (_wallY));
                if (_tileIsValid
                    && (DAT_TileMapState::instance.LogicLayer[_wallTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                    this->units[unitID].shootTargetMicroX = this->units[unitID].attackAtTileX * 8;
                    this->units[unitID].shootTargetMicroY = this->units[unitID].attackAtTileY * 8;
                    this->units[unitID].shootTargetZ = ((int)(DAT_TileMapState::instance.HeightLayer[_wallTile]
                                                            - DAT_TileMapState::instance.DefaultHeightLayer[_wallTile])
                                                           / 2)
                        + DAT_TileMapState::instance.DefaultHeightLayer[_wallTile];
                    this->units[unitID].shootTargetedUnit = -1;
                    return TRUE;
                }
            } else {
                if ((this->units[unitID].targetingType != OpenSHC::Map::Units::UIT_ATTACK_LAND)
                    && (this->units[unitID].targetingType != OpenSHC::Map::Units::UIT_THROW_COW)) {
                    if (_entityType == OpenSHC::Map::Entities::ET_CATAPULT) {
                        return FALSE;
                    }
                    if (_entityType == OpenSHC::Map::Entities::ET_TREBUCHET) {
                        return FALSE;
                    }
                    int* const _enemyUIDs
                        = DAT_GameState::instance.mapAndTime.playerEnemenyUnitUIDShortList[_unitPlayerID];
                    for (int _enemyIndex = 0;
                        _enemyIndex < DAT_GameState::instance.playerDataArray[_unitPlayerID].enemies; ++_enemyIndex) {
                        _targetID = DAT_GameState::instance.playerDataArray[_unitPlayerID].enemyIDArray[_enemyIndex];
                        if (this->units[_targetID].dying != 0) {
                            continue;
                        }
                        if (this->units[_targetID].uid != _enemyUIDs[_enemyIndex]) {
                            continue;
                        }
                        switch (this->units[_targetID].unitType) {
                        case OpenSHC::Map::Units::UT_ANTELOPESHDEER:
                            /* only hunters shoot deer */
                            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_HUNTER) {
                                break;
                            }
                            continue;
                        case OpenSHC::Map::Units::UT_RABBIT: {
                            int const _tribeID = this->units[unitID].tribeID;
                            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_HUNTER) {
                                continue;
                            }
                            if (_tribeID <= 0) {
                                continue;
                            }
                            if (DAT_TribesState::instance.tribes[_tribeID].containsRabbit == 0) {
                                continue;
                            }
                            break;
                        }
                        case OpenSHC::Map::Units::UT_LIONSHWOLF: {
                            int const _enemyTribeID = this->units[_targetID].tribeID;
                            if (DAT_TribesState::instance.tribes[_enemyTribeID].unknownBool02 != 0) {
                                continue;
                            }
                            if (DAT_TribesState::instance.tribes[_enemyTribeID].unknownBool01 == 0) {
                                if (this->units[_targetID].state.generic
                                    != OpenSHC::Map::Units::States::US_UNKNOWN_207) {
                                    continue;
                                }
                                if (this->units[this->units[_targetID].targetedUnitID__OR__engineerMannedSiegeEngineRef]
                                        .isStalked
                                    != 0) {
                                    continue;
                                }
                            }
                            break;
                        }
                        case OpenSHC::Map::Units::UT_CAGEDOG:
                            if (DAT_GameState::instance.mapAndTime
                                    .playerTeams[this->units[_targetID].displayColorPlayerID]
                                == DAT_GameState::instance.mapAndTime.playerTeams[this->units[unitID].owner]) {
                                continue;
                            }
                            break;
                        case OpenSHC::Map::Units::UT_A_ASSASSIN:
                            if (DAT_UnitsState::instance.units[_targetID].assassinsMicroDistanceToEnemyUnk > 160) {
                                continue;
                            }
                            break;
                        }
                        int const _yTileDifference = _microYUnit / 8 - this->units[_targetID].microYPosition / 8;
                        int const _xTileDifference = _microXUnit / 8 - this->units[_targetID].microXPosition / 8;
                        if (_xTileDifference * _xTileDifference + _yTileDifference * _yTileDifference > _rangeSquared) {
                            continue;
                        }
                        int const _enemyMicroX = this->units[_targetID].microXPosition;
                        int _xDistance;
                        if (_microXUnit > _enemyMicroX) {
                            _xDistance = _microXUnit - _enemyMicroX;
                        } else {
                            _xDistance = _enemyMicroX - _microXUnit;
                        }
                        int const _enemyMicroY = this->units[_targetID].microYPosition;
                        int _yDistance;
                        if (_microYUnit > _enemyMicroY) {
                            _yDistance = _microYUnit - _enemyMicroY;
                        } else {
                            _yDistance = _enemyMicroY - _microYUnit;
                        }
                        int _score = _xDistance;
                        if (_score < _yDistance) {
                            _score = _yDistance;
                        }
                        /* targets that others already aim at score worse */
                        _score += this->units[_targetID].field_0x3dc * 50;
                        if (_entityType == OpenSHC::Map::Entities::ET_MANGONEL) {
                            /* mangonels prefer siege engines, other targets only for a human player */
                            switch (this->units[_targetID].unitType) {
                            case OpenSHC::Map::Units::UT_E_ENGINEER:
                            case OpenSHC::Map::Units::UT_S_CATAPULT:
                            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                            case OpenSHC::Map::Units::UT_S_MANGONEL:
                            case OpenSHC::Map::Units::UT_S_TOWER:
                            case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                            case OpenSHC::Map::Units::UT_S_SHIELD:
                            case OpenSHC::Map::Units::UT_S_BALLISTA:
                            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                break;
                            default:
                                if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[this->units[unitID].owner]
                                    != -1) {
                                    continue;
                                }
                                if (this->units[_targetID].isSelectable_OR_matchTime != 0) {
                                    _score = _score * 3 + 100;
                                } else {
                                    _score = (_score * 5 + 50) * 2;
                                }
                            }
                            if (_score == -1) {
                                continue;
                            }
                        } else if (_entityType == OpenSHC::Map::Entities::ET_BALLISTA) {
                            switch (this->units[_targetID].unitType) {
                            case OpenSHC::Map::Units::UT_E_ENGINEER:
                            case OpenSHC::Map::Units::UT_S_CATAPULT:
                            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                            case OpenSHC::Map::Units::UT_S_MANGONEL:
                            case OpenSHC::Map::Units::UT_LORD:
                            case OpenSHC::Map::Units::UT_S_TOWER:
                            case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                            case OpenSHC::Map::Units::UT_S_SHIELD:
                            case OpenSHC::Map::Units::UT_S_BALLISTA:
                            case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                _score = _score * 2 + 100;
                                break;
                            case OpenSHC::Map::Units::UT_E_ARCHER:
                            case OpenSHC::Map::Units::UT_E_XBOW:
                            case OpenSHC::Map::Units::UT_E_SPEAR:
                            case OpenSHC::Map::Units::UT_E_MACE:
                            case OpenSHC::Map::Units::UT_E_LADDER:
                            case OpenSHC::Map::Units::UT_A_ARCHER:
                            case OpenSHC::Map::Units::UT_A_SLAVE:
                            case OpenSHC::Map::Units::UT_A_SLINGER:
                            case OpenSHC::Map::Units::UT_A_ASSASSIN:
                            case OpenSHC::Map::Units::UT_A_HARCHER:
                                _score = _score * 5 + 200;
                                break;
                            case OpenSHC::Map::Units::UT_E_PIKE:
                            case OpenSHC::Map::Units::UT_E_SWORD:
                            case OpenSHC::Map::Units::UT_E_KNIGHT:
                            case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                                break;
                            default:
                                _score = (_score * 5 + 200) * 2;
                            }
                        } else if (_entityType == OpenSHC::Map::Entities::ET_FIREBALLISTA) {
                            switch (this->units[_targetID].unitType) {
                            case OpenSHC::Map::Units::UT_E_ENGINEER:
                            case OpenSHC::Map::Units::UT_S_CATAPULT:
                            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                            case OpenSHC::Map::Units::UT_S_MANGONEL:
                            case OpenSHC::Map::Units::UT_S_TOWER:
                            case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                            case OpenSHC::Map::Units::UT_S_SHIELD:
                            case OpenSHC::Map::Units::UT_S_BALLISTA:
                            case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                _score = _score * 2 + 100;
                                break;
                            case OpenSHC::Map::Units::UT_LORD:
                                /* a human player's fire ballista leaves the lord alone */
                                if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[_unitPlayerID] == -1) {
                                    continue;
                                }
                                _score = _score * 5 + 200;
                                break;
                            case OpenSHC::Map::Units::UT_E_ARCHER:
                            case OpenSHC::Map::Units::UT_E_XBOW:
                            case OpenSHC::Map::Units::UT_E_SPEAR:
                            case OpenSHC::Map::Units::UT_E_MACE:
                            case OpenSHC::Map::Units::UT_E_LADDER:
                            case OpenSHC::Map::Units::UT_A_ARCHER:
                            case OpenSHC::Map::Units::UT_A_SLAVE:
                            case OpenSHC::Map::Units::UT_A_SLINGER:
                            case OpenSHC::Map::Units::UT_A_ASSASSIN:
                            case OpenSHC::Map::Units::UT_A_HARCHER:
                                _score = _score * 5 + 200;
                                break;
                            case OpenSHC::Map::Units::UT_E_PIKE:
                            case OpenSHC::Map::Units::UT_E_SWORD:
                            case OpenSHC::Map::Units::UT_E_KNIGHT:
                            case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                                break;
                            default:
                                continue;
                            }
                            if (_score == -1) {
                                continue;
                            }
                        } else {
                            if (this->units[_targetID].field_0x3ff != 0
                                && DAT_GameSynchronyState::instance
                                        .currentPlayerFullIDArray[this->units[_targetID].owner]
                                    == -1) {
                                _score /= 3;
                            }
                            switch (this->units[_targetID].unitType) {
                            case OpenSHC::Map::Units::UT_E_ARCHER:
                            case OpenSHC::Map::Units::UT_E_XBOW:
                            case OpenSHC::Map::Units::UT_A_ARCHER:
                            case OpenSHC::Map::Units::UT_A_HARCHER:
                                _score += 75;
                                break;
                            case OpenSHC::Map::Units::UT_E_SPEAR:
                            case OpenSHC::Map::Units::UT_E_PIKE:
                            case OpenSHC::Map::Units::UT_E_MACE:
                            case OpenSHC::Map::Units::UT_E_SWORD:
                            case OpenSHC::Map::Units::UT_E_KNIGHT:
                            case OpenSHC::Map::Units::UT_A_SLAVE:
                            case OpenSHC::Map::Units::UT_A_SLINGER:
                            case OpenSHC::Map::Units::UT_A_ASSASSIN:
                            case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                                _score = _score * 5 + 200;
                                break;
                            case OpenSHC::Map::Units::UT_E_LADDER:
                                _score = _score * 7 + 300;
                                break;
                            case OpenSHC::Map::Units::UT_E_ENGINEER:
                            case OpenSHC::Map::Units::UT_S_CATAPULT:
                            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                            case OpenSHC::Map::Units::UT_LORD:
                                _score = _score * 2 + 100;
                                break;
                            case OpenSHC::Map::Units::UT_S_MANGONEL:
                            case OpenSHC::Map::Units::UT_S_BALLISTA:
                            case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                break;
                            default:
                                _score = (_score * 5 + 200) * 2;
                                break;
                            }
                        }
                        if (_score < _bestScore || _score < _bestUntargetedScore) {
                            int const _shotFlightDistance
                                = MACRO_CALL_MEMBER(OpenSHC::Map::Entities::EntityState_Func::arrowShootingRelated,
                                    DAT_EntityState::ptr)(_microXUnit, _microYUnit, _unitTotalHeight + 30,
                                    this->units[_targetID].microXPosition, _enemyMicroY,
                                    this->units[_targetID].terrainOrClimbHeight + this->units[_targetID].buildingHeight
                                        + 26);
                            if (_shotFlightDistance > 0) {
                                if (_score < _bestScore) {
                                    _shotDistance = _shotFlightDistance;
                                    _bestScore = _score;
                                    _validTargetID = _targetID;
                                }
                                if (this->units[_targetID].field_0x39a == 0 && _score < _bestUntargetedScore) {
                                    _untargetedShotDistance = _shotFlightDistance;
                                    _bestUntargetedScore = _score;
                                    _untargetedTargetID = _targetID;
                                }
                            }
                        }
                    }
                    if (_validTargetID == 0) {
                        return FALSE;
                    }
                    if (_untargetedTargetID != 0 && _bestUntargetedScore < (_bestScore * 3) / 2) {
                        _validTargetID = _untargetedTargetID;
                        _shotDistance = _untargetedShotDistance;
                    }
                    if (_entityType == OpenSHC::Map::Entities::ET_MANGONEL) {
                        this->units[unitID].shootTargetedUnit = -2;
                        this->units[unitID].shootTargetMicroX = this->units[_validTargetID].microXPosition;
                        this->units[unitID].shootTargetMicroY = this->units[_validTargetID].microYPosition;
                        this->units[unitID].shootTargetZ = this->units[_validTargetID].terrainOrClimbHeight;
                        return TRUE;
                    }
                    if (_entityType == OpenSHC::Map::Entities::ET_FIREBALLISTA
                        || _entityType == OpenSHC::Map::Entities::ET_BALLISTA) {
                        this->units[unitID].shootTargetedUnit = _validTargetID;
                        this->units[unitID].targetUID = this->units[_validTargetID].uid;
                        this->units[unitID].distanceToEnemyUnitLadders = _shotDistance;
                        this->units[unitID].shootTargetMicroX = this->units[_validTargetID].microXPosition;
                        this->units[unitID].shootTargetMicroY = this->units[_validTargetID].microYPosition;
                        this->units[unitID].shootTargetZ = this->units[_validTargetID].terrainOrClimbHeight;
                        return TRUE;
                    }
                    ++this->units[_validTargetID].field_0x3dc;
                    this->units[unitID].shootTargetedUnit = _validTargetID;
                    this->units[unitID].field_0x3de = _validTargetID;
                    this->units[unitID].targetUID = this->units[_validTargetID].uid;
                    this->units[unitID].distanceToEnemyUnitLadders = _shotDistance;
                    if (_shotDistance > 100) {
                        this->units[unitID].jugglerCount = 0;
                        this->units[_validTargetID].field_0x39a = 1;
                        return TRUE;
                    }
                    int const _targetTotalHeight
                        = this->units[_validTargetID].terrainOrClimbHeight + this->units[_validTargetID].buildingHeight;
                    int const _shooterTotalHeight
                        = this->units[unitID].buildingHeight + this->units[unitID].terrainOrClimbHeight;
                    if (_shooterTotalHeight > _targetTotalHeight + 70) {
                        this->units[unitID].jugglerCount = 1;
                        this->units[_validTargetID].field_0x39a = 1;
                        return TRUE;
                    }
                    // 0 when level with the target, -1 when shooting up at it
                    if (_shooterTotalHeight >= _targetTotalHeight - 70) {
                        this->units[unitID].jugglerCount = 0;
                    } else {
                        this->units[unitID].jugglerCount = -1;
                    }
                    this->units[_validTargetID].field_0x39a = 1;
                    return TRUE;
                }
                int _attackTileY = this->units[unitID].attackAtTileY;
                int _attackTileX = this->units[unitID].attackAtTileX;
                this->units[unitID].jugglerCount = -1;
                BOOLEnum _tileIsValid = MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                    DAT_ViewportRenderState::ptr)(_attackTileX, (_attackTileY));
                if (_tileIsValid) {
                    _attackTileX = this->units[unitID].attackAtTileX;
                    this->units[unitID].shootTargetMicroX = _attackTileX * 8;
                    this->units[unitID].shootTargetedUnit = -1;
                    this->units[unitID].shootTargetMicroY = _attackTileY * 8;
                    this->units[unitID].shootTargetZ
                        = DAT_TileMapState::instance
                              .HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[_attackTileY].addXgetTile
                                  + _attackTileX];
                    return TRUE;
                }
            }
            this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
            return FALSE;
        }

    }
}
}
