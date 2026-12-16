#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x00572E80
    void Units::UpdateSlinger()
    {
        int owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].countSlingers2++;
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
                if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 14, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].countSlingers++;
            } else if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                               == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                           || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                               == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                           || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                               == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                           || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                               == OpenSHC::Map::Units::UIT_ATTACK_LAND)
                && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                    DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance > 400) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_SIT_DOWNUnk;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance > 432) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STAND_UPUnk;
            } else if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                    DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STAND_UPUnk;
            }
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
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance <= 432
                        && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                        DAT_GameState.playerDataArray[owner].countSlingers++;
                        return;
                    }
                    if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 14, DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                            DAT_BuildingsState.DAT_TempYOffset, 0);
                    }
                }
            }
            DAT_GameState.playerDataArray[owner].countSlingers++;
            return;
        case OpenSHC::Map::Units::States::US_STATE_2Unk:
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
        case OpenSHC::Map::Units::States::US_UNKNOWN_123:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker > 70) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementRunUpTime != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].isRallyingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isMatchingSpeed) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementType_OR_targetUnitID == 0) {
                // both arms store the same pair: the original tests the movement type (one arm loses the match)
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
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
                int target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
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
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2c4
                    == OpenSHC::Map::Units::States::US_UNKNOWN_123) {
                    DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_UNKNOWN_123;
                    }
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
            int tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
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
                      .ANIM_Slinger_Melee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile;
            int isWall = DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_WALL_OR_GATEHOUSE;
            // without a value: it is read behind the if / else, and with one (0, or the tile's building read here) the
            // match is lost
            int building;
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
                if (DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]) {
                    damage = 1;
                } else {
                    damage = 4;
                }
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
                int attacker = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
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
            return;
        }
        case OpenSHC::Map::Units::States::US_CLIMBING_LADDER:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 889;
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        case OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk: {
            // loading the sling
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x58 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .ANIM_Slinger_4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                int targetX;
                int targetY;
                int target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                if (target > 0) {
                    targetX = DAT_UnitsState.units[target].x;
                    targetY = DAT_UnitsState.units[target].y;
                } else {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            != OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                        || DAT_BuildingsState
                                .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                .uid
                            != DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_AIM_WEAPONUnk;
                        return;
                    }
                    targetX = DAT_BuildingsState
                                  .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                  .x
                        + DAT_BuildingsState
                                .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                .widthOrHeight
                            / 2;
                    targetY = DAT_BuildingsState
                                  .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                  .y
                        + DAT_BuildingsState
                                .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                                .widthOrHeight
                            / 2;
                }
                if (targetX != 0) {
                    // too far away to throw
                    if ((targetX - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x)
                                * (targetX - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x)
                            + (targetY - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                                * (targetY - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                        > 484) {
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 449
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 353
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 545
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            return;
        }
        case OpenSHC::Map::Units::States::US_AIM_WEAPONUnk: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_SLING_THROW);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .x,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .y);
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                == OpenSHC::Map::Units::UIT_LIGHT_PITCH) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_TileMapState
                        .pitchDitches[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .x,
                    DAT_TileMapState
                        .pitchDitches[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .ANIM_Slinger_Throwing[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 449
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .ANIM_Slinger_Throwing[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 353
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .ANIM_Slinger_Throwing[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 545
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            int target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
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
            return;
        }
        case OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x2c7c[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 449
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x2c7c[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 353
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].jugglerCount == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x2c7c[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 545
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 12
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x40e = false;
                int target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                // compared with -1, as the original does (>= 0 loses the match)
                if (target > -1) {
                    int flightTime = DAT_EntityState.arrowShootingRelated(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight + 30
                            + DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight,
                        DAT_UnitsState.units[target].microXPosition, DAT_UnitsState.units[target].microYPosition,
                        DAT_UnitsState.units[target].terrainOrClimbHeight + 26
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
                        DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_SLINGER,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ + 30);
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 0;
                    }
                } else {
                    DAT_UnitsState.prepareProjectileTarget(DAT_CurrentUnitSlotID, -1, 200);
                    DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_UNKNOWN_35,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ + 30);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            return;
        case OpenSHC::Map::Units::States::US_STAND_UPUnk:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                // standing up
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x58 = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x2b80[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 664;
                }
            } else {
                if ((DAT_CurrentUnitSlotID & 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                              .field_0x2ba0[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                              .ANIM_Slinger_8[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 649;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 648;
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            return;
        case OpenSHC::Map::Units::States::US_SIT_DOWNUnk: {
            // idling, sitting down now and then
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2ac = 10;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = DAT_CurrentUnitSlotID & 15;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
            }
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                // sitting down
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp.ANIM_Slinger_Idle_101_sit_down
                          [DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 664;
                }
                // a selected slinger in a single player game stops idling
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected != 0
                    && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitHasBecomeIdle = 1;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 107) {
                // sitting
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                if ((DAT_CurrentUnitSlotID & 1) == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp.ANIM_Slinger_Idle_1_0x6a_0x6b
                              [DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp.ANIM_Slinger_Idle_2_0x6a_0x6b
                              [DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 664;
                }
                // a selected slinger in a single player game stops idling
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected != 0
                    && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitHasBecomeIdle = 1;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                // standing up
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x58 = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x2b80[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 664;
                }
            } else {
                // standing
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber
                    > (DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 7) + 1) {
                    DAT_UnitHasBecomeIdle = 1;
                }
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
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected != 0
                && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 100;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
                }
                return;
            }
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated == 0
                && (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile]
                       & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                    == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 101;
                return;
            }
            if ((DAT_TileMapState.LogicLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile]
                    & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                    != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 100;
            }
            return;
        }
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
            return;
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .ANIM_Frames_UnitDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 706;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 682;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 730;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 706;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x824[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 746;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 730;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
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
                      .ANIM_Slinger_Melee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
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
            return;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].killedFlagUnk != 0) {
                return;
            }
            DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
            if (owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_GameState.mapAndTime
                    .hitsDealtToPlayerArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID]++;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                == DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_GameState.mapAndTime.emenyHitArray[owner]++;
            }
            return;
        }
    }

}
}
