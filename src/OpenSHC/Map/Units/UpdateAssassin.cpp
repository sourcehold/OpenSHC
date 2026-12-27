#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Enums/HitSoundMaterial.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DWORD_00ee1064.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005748F0
    // FUNCTION: STRONGHOLDCRUSADER 0x005744D0
    void Units::UpdateAssassin()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].countAssassins++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlaySpriteID = OpenSHC::IO::Graphics::GID_ASSASIN_ROPE;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_TribesState.addUnitToNewTribe(DAT_CurrentUnitSlotID);
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic != OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 0;
        }
        switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.assassin) {
        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                // signed: the original keeps -1 in a register for this decrement
                --(char&)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown;
                if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_RALLYING;
                if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 13, DAT_CurrentUnitSlotID)) {
                    DAT_PathFindingState.isAssassinMove = 1;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].countAssassinsAndArabianSwordsman++;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.assassin = OpenSHC::Map::Units::States::USAS_IDLING;
            return;
        case OpenSHC::Map::Units::States::US_RALLYING:
            // gathering at the keep
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk++;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
                if ((int)(DAT_GameCore.mapTimeInTicks + DAT_CurrentUnitSlotID)
                            % OpenSHC::Map::Units::UICI_TICKS_BETWEEN_CHECKS
                        == 0
                    && DAT_BuildingsState.getKeepLocationForAIUnit(owner, 13, DAT_CurrentUnitSlotID)) {
                    DAT_PathFindingState.isAssassinMove = 1;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
            }
            DAT_GameState.playerDataArray[owner].countAssassinsAndArabianSwordsman++;
            break;
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].rallyMode != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                <= OpenSHC::Map::Units::CEDI_MELEE_ENGAGE) {
                // sneaking
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].tribeBehaviorType
                == OpenSHC::Map::Units::STBT_0x400) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            if (DAT_UnitsState.handleUnitMovementWhenTargetingBuildings(DAT_CurrentUnitSlotID) <= 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType == 1015) {
                // arrived at a moat to fill
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = DAT_TileMapState.returnOwnedMoatAtTile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_FILL_MOAT;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                        = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                              [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile];
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile
                        - DAT_ViewportRenderState
                              .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                      .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine]
                              .addXgetTile;
                    break;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL;
            return;
        case OpenSHC::Map::Units::States::US_APPEAR: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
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
            break;
        }
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .assassinMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 6) {
                OpenSHC::Map::Enums::HitSoundMaterialInt const material = DAT_TileMapState.getBuildingHurtSFXID(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile);
                if (material == OpenSHC::Map::Enums::HSM_WOOD) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_WOOD);
                } else if (material == OpenSHC::Map::Enums::HSM_STONE) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_STONE);
                }
            }
            int building
                = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile];
            if (building == 0
                && (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                       & OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                    == 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile;
            int const isWall = DAT_TileMapState.LogicLayer[tile] & OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
            int damage;
            if (isWall != 0) {
                damage = OpenSHC::Map::Units::BDBU_ASSASSIN_WALL;
            } else {
                building = DAT_TileMapState.BuildingLayer[tile];
                if (building <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                if (DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]) {
                    damage = OpenSHC::Map::Units::BDBU_ASSASSIN_GATE_OR_TOWER;
                } else {
                    damage = OpenSHC::Map::Units::BDBU_ASSASSIN_OTHER;
                }
            }
            if (DAT_TileMapState.processDamageToBuildingWithoutUnit(tile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, damage,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE)) {
                // the building has been destroyed
                if (isWall != 0 && DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
            } else {
                int const attacker = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[attacker] == -1) {
                    // AI players give up on walls, gates and towers that are too dangerous
                    if (isWall != 0) {
                        if (DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                + OpenSHC::Map::Units::ABAG_WALL_PATH_COST_MARGIN) {
                            if (DAT_TribesState.moveUnitToBehaviorTarget(DAT_CurrentUnitSlotID,
                                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                                return;
                            }
                            // then-arm, return in the else: the original jumps from here into the block above; an early
                            // return moves it
                            if (!DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                            } else {
                                return;
                            }
                        }
                    } else if (DAT_BuildingDefinedData
                                   .IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                        && DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                + OpenSHC::Map::Units::ABAG_GATE_OR_TOWER_PATH_COST_MARGIN
                        && !DAT_TribesState.moveUnitToBehaviorTarget(
                            DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            break;
        }
        case OpenSHC::Map::Units::States::US_ASSASSIN_THROWING_HOOK:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            // the higher the wall, the higher the throw
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 70) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .assassinThrowHookLow[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 160) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .assassinThrowHookMedium[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .assassinThrowHookHigh[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 449;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 441
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_GH_SWING);
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_GH_CATCH);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_ASSASSIN_CLIMBING_UP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength = 32;
            // warn the player whose wall is scaled
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID
                && DAT_GameSynchronyState.currentPlayerSlotID
                    == (char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].ownerOfAssassinScaledObject
                && timeGetTime() - DWORD_00ee1064 > 30000) {
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                    || DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                        != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
                    // "General_Warning18.wav"
                    DAT_SFXState.playWAVSFX(s_General_Warning18_wav_005abedc);
                }
                DWORD_00ee1064 = timeGetTime();
            }
            break;
        case OpenSHC::Map::Units::States::US_ASSASSIN_START_CLIMBING_DOWN:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .assassinStartClimbingDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 449;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 441
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_ASSASSIN_CLIMBING_DOWN;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength = 32;
            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ROPE_SLIDE);
            break;
        case OpenSHC::Map::Units::States::US_ASSASSIN_CLIMBING_UP:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength -= 2;
            }
            // rope length: an if chain as in the original; a for loop over the thresholds loses the match
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 70) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 7;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 6;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 130) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 5;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 160) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 4;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 190) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 3;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 210) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 2;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .assassinClimbingUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 625;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 617
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber < 10
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 16)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress++;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress
                < DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference - 35) {
                return;
            }
            // reached the top
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.commitMimmicLocation(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 0;
            break;
        case OpenSHC::Map::Units::States::US_ASSASSIN_CLIMBING_DOWN:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference;
                DAT_UnitsState.commitMimmicLocation(DAT_CurrentUnitSlotID);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength -= 2;
            }
            // rope length: an if chain as in the original; a for loop over the thresholds loses the match
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 70) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 7;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 6;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 130) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 5;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 160) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 4;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 190) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 3;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].assassinHeightDifference < 210) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 2;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 657;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress -= 4;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress > 30) {
                return;
            }
            // landed
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeBlendStrength = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRopeClimbing = 0;
            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ASS_LAND);
            break;
        case OpenSHC::Map::Units::States::US_CLIMBING_LADDER:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
            break;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            break;
        case OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                    DAT_BuildingsState.prepareCampgroundCoords(owner);
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            break;
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK: {
            int const previousGfx = DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                int const attacked = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 7) {
                    DAT_UnitsState.playHurtSFXForUnit(attacked);
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5) {
                    int const type = DAT_UnitsState.units[attacked].unitType;
                    if (type == OpenSHC::Map::Units::UT_E_SPEAR || type == OpenSHC::Map::Units::UT_E_PIKE
                        || type == OpenSHC::Map::Units::UT_LORD || type == OpenSHC::Map::Units::UT_E_MACE
                        || type == OpenSHC::Map::Units::UT_E_SWORD || type == OpenSHC::Map::Units::UT_E_KNIGHT
                        || type == OpenSHC::Map::Units::UT_A_ASSASSIN || type == OpenSHC::Map::Units::UT_A_SWORDSMAN) {
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STEEL1);
                    }
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 4) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ASS_SWISH);
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .assassinMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber != previousGfx) {
                // motion blur of the previous frames
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = previousGfx;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            break;
        }
        case OpenSHC::Map::Units::States::USAS_IDLING: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 10;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk++;
            int const variant = DAT_CurrentUnitSlotID & 3;
            if (variant == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .assassinIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (variant == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .assassinIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (variant == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .assassinIdle3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .assassinIdle4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 785;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 784;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                DAT_UnitHasBecomeIdle = 1;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            break;
        }
        case OpenSHC::Map::Units::States::US_DEATH_01:
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress >= 8) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress -= 8;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .assassinDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 828;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 804;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .assassinDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 874;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 850;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .assassinStoneDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 850;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 828;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleCounterUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic != 0) {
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
            break;
        }
    }

}
}
