#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADER 0x005769F0
    void Units::UpdateFireThrower()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].countFirethrowers++;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime == 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = (short)DAT_GameCore.mapTimeInTicks;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x430 = 1;
        DAT_TribesState.addUnitToNewTribe(DAT_CurrentUnitSlotID);
        switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic) {
        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_RALLYING;
                if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 15, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].countFireThrowers++;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND) {
                if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                        DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                    }
                    return;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance > 400) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_SIT_DOWNUnk;
                return;
            }
            // the original has this arm although it can never be true behind the > 400 test above
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance > 432) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STAND_UPUnk;
                return;
            }
            if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                    DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STAND_UPUnk;
            return;
        case OpenSHC::Map::Units::States::US_RALLYING:
            // gathering at the keep
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
                if (((int)DAT_GameCore.mapTimeInTicks + DAT_CurrentUnitSlotID) % 40 == 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance <= 160
                        && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                        DAT_GameState.playerDataArray[owner].countFireThrowers++;
                        return;
                    }
                    if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 15, DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                            DAT_BuildingsState.DAT_TempYOffset, 0);
                    }
                }
            }
            DAT_GameState.playerDataArray[owner].countFireThrowers++;
            return;
        case OpenSHC::Map::Units::States::US_STATE_2Unk:
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
        case (UnitState)123:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker > 70) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            }
            if ((DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].isRallyingUnk != 0
                    || DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1)
                && DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].unitStance
                    != OpenSHC::Map::Units::Behavior::USE_STAND_GROUND
                && DAT_CurrentUnitSlotID == DAT_UnitsState.units[DAT_CurrentUnitSlotID].selectionTargetUnitID
                && ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicksUnk)
                       & 31)
                    == 0
                && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                if (target > 0) {
                    // the leader of a moving group shoots at an enemy: the whole group shoots
                    DAT_TribesState.giveTribeAnInstruction(DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID,
                        OpenSHC::Map::Units::UIT_SHOOT_TARGETUnk, target, DAT_UnitsState.units[target].uid, 0);
                    return;
                }
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2c4 == 123) {
                    DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
                        // a ternary: the original picks the state without a branch
                        ? OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk
                        : (UnitState)123;
                }
                if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].tribeBehaviorType
                    == OpenSHC::Map::Units::STBT_0x400) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                }
            }
            if (DAT_UnitsState.handleUnitMovementWhenTargetingBuildings(DAT_CurrentUnitSlotID) > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL;
            }
            return;
        case OpenSHC::Map::Units::States::US_APPEAR: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker > 70) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            // arrived at the map edge: jump to the actual appear tile
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                 .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID;
            DAT_UnitsState.setPositionOfUnit(DAT_CurrentUnitSlotID,
                tile
                    - DAT_ViewportRenderState
                        .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                        .addXgetTile,
                DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile], DAT_TileMapState.HeightLayer[tile]);
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].plannedDestinationX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].plannedDestinationY, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].fadeType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].fadeCounter = 0;
            return;
        }
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x33f4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 129;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile;
            int const isWall = DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_WALL_OR_GATEHOUSE;
            // no value on the wall path, where the original leaves its stack slot unset
            int building;
            // set in each arm below: 2 for a wall, 1 or 4 for a building
            int damage;
            if (isWall != 0) {
                damage = 2;
            } else {
                building = DAT_TileMapState.BuildingLayer[tile];
                if (building <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                    return;
                }
                damage = DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                    // a ternary: the original picks the damage without a branch
                    ? 1
                    : 4;
            }
            if (DAT_TileMapState.processDamageToBuildingThunk(tile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, damage,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE)) {
                // the building has been destroyed
                if (isWall != 0) {
                    if (DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                        return;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unknownDigMoatOrWallAttackFlag1015)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                }
            } else {
                // read again, not `owner`: the original loads the owner from the unit here
                int const attacker = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[attacker] == -1) {
                    // AI players give up on walls that are too dangerous
                    if (isWall != 0) {
                        if (DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].someMinimumDistance + 15) {
                            if (DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                                return;
                            }
                        }
                    } else if (DAT_BuildingDefinedData
                                   .IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                        && DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].someMinimumDistance + 10) {
                        if (!DAT_TribesState.moveUnitToBehaviorTarget(DAT_CurrentUnitSlotID,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].unknownDigMoatOrWallAttackFlag1015)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                        }
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            break;
        }
        case OpenSHC::Map::Units::States::US_CLIMBING_LADDER:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 889;
            break;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            break;
        case OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk: {
            // preparing the throw
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 6;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x58 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x34d4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                // set in each arm of the target test below
                int targetX;
                int targetY;
                int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                if (target > 0) {
                    targetX = DAT_UnitsState.units[target].x;
                    targetY = DAT_UnitsState.units[target].y;
                } else {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                        if (DAT_BuildingsState
                                .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                .uid
                            != DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_AIM_WEAPONUnk;
                            return;
                        }
                        int const halfSize
                            = DAT_BuildingsState
                                  .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                  .widthOrHeight
                            / 2;
                        targetX
                            = DAT_BuildingsState
                                  .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                  .x
                            + halfSize;
                        targetY
                            = DAT_BuildingsState
                                  .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                  .y
                            + halfSize;
                    } else {
                        if (target != -1) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_AIM_WEAPONUnk;
                            return;
                        }
                        targetX = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX / 8;
                        targetY = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY / 8;
                    }
                }
                if (targetX != 0) {
                    // too far away to throw
                    int const dy = targetY - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y;
                    int const dx = targetX - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x;
                    if (dx * dx + dy * dy > 11 * 11) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3bc = -40;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                        return;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_AIM_WEAPONUnk;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 313
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            break;
        }
        case OpenSHC::Map::Units::States::US_AIM_WEAPONUnk: {
            // throwing
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .x,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .y);
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit == -2) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX / 8,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY / 8);
            } else {
                DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x34ec[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 313
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            // tested again, as the original does (one if for both loses the match)
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
            if (target >= 0) {
                if (DAT_UnitsState.units[target].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID != DAT_UnitsState.units[target].uid
                    || DAT_UnitsState.units[target].dying != 0) {
                    if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX
                    = DAT_UnitsState.units[target].microXPosition;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY
                    = DAT_UnitsState.units[target].microYPosition;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ
                    = DAT_UnitsState.units[target].terrainOrClimbHeight + DAT_UnitsState.units[target].buildingHeight;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk;
            break;
        }
        case OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk:
            // the fire is thrown
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x3510[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 313
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 20
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x40e = false;
                int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                // `> -1` where the aim state has `>= 0`: the original compares with -1 here
                if (target > -1) {
                    int const flightTime = DAT_EntityState.arrowShootingRelated(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight + 30
                            + DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight,
                        DAT_UnitsState.units[target].microXPosition, DAT_UnitsState.units[target].microYPosition,
                        DAT_UnitsState.units[target].terrainOrClimbHeight
                            + DAT_UnitsState.units[target].buildingHeight);
                    if (flightTime <= 0
                        || DAT_UnitsState.units[target].uid != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID
                        || DAT_UnitsState.units[target].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                        || DAT_UnitsState.units[target].dying != 0) {
                        if (!DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                        } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_AIM_WEAPONUnk;
                        }
                    } else {
                        DAT_UnitsState.prepareProjectileTarget(DAT_CurrentUnitSlotID, target, flightTime);
                        DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_FIRETHROWER,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ);
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_FIRE_THROW);
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 0;
                    }
                } else {
                    DAT_UnitsState.prepareProjectileTarget(DAT_CurrentUnitSlotID, -1, 200);
                    DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID,
                        OpenSHC::Map::Entities::ET_FIRETHROWER_UNTARGETED,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ + 30);
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_FIRE_THROW);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            break;
        case OpenSHC::Map::Units::States::US_STAND_UPUnk:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 == 0
                && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_LAND)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 1;
                DAT_UnitHasBecomeIdle = 1;
            }
            if ((DAT_CurrentUnitSlotID & 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x3440[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x3474[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 545;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 544;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::US_SIT_DOWNUnk:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2ac = 10;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance < 400
                || (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 == 0
                    && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_ATTACK_LAND))) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 1;
                DAT_UnitHasBecomeIdle = 1;
            }
            if ((DAT_CurrentUnitSlotID & 1) == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .ANIM_FireThrower_Idle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .ANIM_FireThrower_Idle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 560;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance <= 400
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                    == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            }
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::US_JESTER_ROAM_TO:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                    DAT_BuildingsState.prepareCampgroundCoords(owner);
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                return;
            }
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            break;
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .ANIM_Frames_UnitDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 608;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 584;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .ANIM_Frames_UnitDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 632;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 608;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x88c[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 652;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 632;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 4) {
                DAT_UnitsState.playHurtSFXForUnit(DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x33f4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 129;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].killedFlagUnk != 0) {
                    return;
                }
                DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
                if (owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameState.mapAndTime.hitsDealtToPlayerArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .lastEncounteredEnemyPlayerID]++;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                    == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameState.mapAndTime.emenyHitArray[owner]++;
                }
                return;
            }
            break;
        }
    }

}
}
