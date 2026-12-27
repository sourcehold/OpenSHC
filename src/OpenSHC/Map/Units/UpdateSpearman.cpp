#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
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
#include "OpenSHC/Globals/DWORD_00ee1050.hpp"
#include "OpenSHC/Globals/DWORD_00ee1054.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0055DE70
    // FUNCTION: STRONGHOLDCRUSADER 0x0055DA50
    void Units::UpdateSpearman()
    {
        int owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].currentSpearmen++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_TribesState.addUnitToNewTribe(DAT_CurrentUnitSlotID);
        switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman) {
        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_RALLYING;
                if (DAT_BuildingsState.isSpaceAvailableAtUnitRallyPoint(owner, 2, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].rallyingUnitCounts[2]++;
            } else {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT) {
                    int moat = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(owner, DAT_CurrentUnitSlotID, 1);
                    if (moat > -1) {
                        DAT_TileMapState.setXYBasedOnMoatID(moat, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
                        DAT_PathFindingState.climbIsIllegal = 1;
                        if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                                DAT_TileMapState.ALG_MoatXResult, DAT_TileMapState.ALG_MoatYResult, 0)) {
                            DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                = (short)DAT_TileMapState.ALG_MoatXResult;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                                = (short)DAT_TileMapState.ALG_MoatYResult;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = moat;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DIG_MOAT;
                            return;
                        }
                        DAT_TileMapState.moats[moat].diggerCrowding -= OpenSHC::Map::MDIG_CROWDING_PER_DIGGER;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                    == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                    int moat = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(owner, DAT_CurrentUnitSlotID, 2);
                    if (moat > -1) {
                        DAT_TileMapState.setXYBasedOnMoatID(moat, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            = (short)DAT_TileMapState.ALG_MoatXResult;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                            = (short)DAT_TileMapState.ALG_MoatYResult;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = moat;
                        if (DAT_TileMapState.setXYBasedOnMoatID(moat, 2, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                            == 0) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                                = OpenSHC::Map::Units::UIT_NO_TARGET;
                            DAT_TileMapState.moats[moat].diggerCrowding -= OpenSHC::Map::MDIG_CROWDING_PER_DIGGER;
                        } else {
                            if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                                    DAT_TileMapState.ALG_MoatXResult, DAT_TileMapState.ALG_MoatYResult, 0)) {
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                    = OpenSHC::Map::Units::States::US_FILL_MOAT;
                                return;
                            }
                            DAT_TileMapState.moats[moat].diggerCrowding -= OpenSHC::Map::MDIG_CROWDING_PER_DIGGER;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                                = OpenSHC::Map::Units::UIT_NO_TARGET;
                        }
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                    }
                }
                if (DAT_GameState.playerDataArray[owner].aiHoldBackTicks > 0
                    && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                            > OpenSHC::Map::Units::CEDI_NEARBY
                        || DAT_GameState.playerDataArray[owner].aiHoldBackTicks
                            == OpenSHC::Map::Units::AIHB_ALL_AI_PLAYERS_TICKS)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman
                        = OpenSHC::Map::Units::States::USSP_CHEERING;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                    > OpenSHC::Map::Units::CEDI_NEARBY) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman
                        = OpenSHC::Map::Units::States::USSP_IDLING_RELAXED;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                    > OpenSHC::Map::Units::CEDI_CLOSE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman
                        = OpenSHC::Map::Units::States::USSP_IDLING_ALERT;
                    return;
                }
                // push away the ladders of attackers close by
                if (DAT_UnitsState.findAndAttackNearbyEnemyLaddermanInPosition(DAT_CurrentUnitSlotID)) {
                    if (DAT_UnitsState.setDestinationForUnit(
                            DAT_CurrentUnitSlotID, DAT_UnitsState.climbX2, DAT_UnitsState.climbY2, 0)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman
                            = OpenSHC::Map::Units::States::USSP_PUSHING_AWAY_LADDER;
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman
                        = OpenSHC::Map::Units::States::USSP_IDLING_ALERT;
                    return;
                }
                // the if keeps the call: with its result unused the compiler drops it, and the original calls it
                if (DAT_UnitsState.returnFalseStub(DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman
                        = OpenSHC::Map::Units::States::USSP_IDLING_ALERT;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.spearman
                    = OpenSHC::Map::Units::States::USSP_IDLING_ALERT;
            }
            return;
        case OpenSHC::Map::Units::States::US_RALLYING:
            // gathering at the rally point
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
                if (((int)DAT_GameCore.mapTimeInTicks + DAT_CurrentUnitSlotID)
                            % OpenSHC::Map::Units::UICI_TICKS_BETWEEN_CHECKS
                        == 0
                    && DAT_BuildingsState.isSpaceAvailableAtUnitRallyPoint(owner, 2, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
            }
            DAT_GameState.playerDataArray[owner].rallyingUnitCounts[2]++;
            return;
        case OpenSHC::Map::Units::States::USSP_PUSHING_AWAY_LADDER:
            // pushing away a ladder
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanPushLadder[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1049;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1041
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks = 1;
                    int ladderDirection = DAT_UnitsState.findAndDestroyAdjacentEnemyLadder(DAT_CurrentUnitSlotID, 1);
                    if (ladderDirection == -1) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = (short)ladderDirection;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 10
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                    && DAT_UnitsState.findAndDestroyAdjacentEnemyLadder(DAT_CurrentUnitSlotID, 0) == 1
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                    && timeGetTime() - DWORD_00ee1054 > 4000) {
                    DAT_SFXState.playUnitSpeech(OpenSHC::Map::Units::UT_E_SPEAR, 33);
                    DWORD_00ee1054 = timeGetTime();
                }
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].rallyMode != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementRunUpTime == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].chasedEnemyUnitID != 0) {
                // charging
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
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
                    return;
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .spearmanMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 649;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 641
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 6) {
                int hurtSFX = DAT_TileMapState.getBuildingHurtSFXID(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile);
                if (hurtSFX == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_WOOD);
                } else if (hurtSFX == 2) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_STONE);
                }
            }
            int tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile;
            int const logic = DAT_TileMapState.LogicLayer[tile];
            int const building = DAT_TileMapState.BuildingLayer[tile];
            if ((logic & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0 && building == 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int damage;
            if ((logic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                damage = OpenSHC::Map::Units::BDBU_SPEARMAN_WALL;
            } else {
                if (building <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                if (DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]) {
                    damage = OpenSHC::Map::Units::BDBU_SPEARMAN_GATE_OR_TOWER;
                } else {
                    damage = OpenSHC::Map::Units::BDBU_SPEARMAN_OTHER;
                }
            }
            if (DAT_TileMapState.processDamageToBuildingWithoutUnit(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, damage,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE)) {
                // the building has been destroyed
                if ((logic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                    if (DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                        return;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
            } else {
                int attacker = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[attacker] == -1) {
                    // AI players give up on walls that are too dangerous
                    if ((logic & LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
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
                            if (DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                                return;
                            }
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                        }
                    } else if (DAT_BuildingDefinedData
                                   .IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                        && DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                + OpenSHC::Map::Units::ABAG_GATE_OR_TOWER_PATH_COST_MARGIN) {
                        if (!DAT_TribesState.moveUnitToBehaviorTarget(DAT_CurrentUnitSlotID,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                        }
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        }
        case OpenSHC::Map::Units::States::US_CLIMBING_LADDER:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        case OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT:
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
            return;
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 6) {
                DAT_UnitsState.playHurtSFXForUnit(DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .spearmanMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 649;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 641
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            return;
        case OpenSHC::Map::Units::States::USSP_DIGGING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_DIG_MOAT: {
            // digging a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DIG_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            int digY
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
            int digX = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                           .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            if (!DAT_ViewportRenderState.xyAreValid(digX, digY)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            int tile = DAT_ViewportRenderState.translationMatrix[digY].addXgetTile + digX;
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine);
            if (DAT_DirectionAlgorithmState.orientation != 15) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection
                    = (short)DAT_DirectionAlgorithmState.orientation;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_MOAT_DIG);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .digMoat[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            int const occupant = DAT_TileMapState.UnitLayer[tile];
            if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_MOAT) == 0
                && (occupant == 0 || DAT_UnitsState.units[occupant].someUnitStat4 != 0)) {
                if (DAT_UnitHasBecomeIdle == 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                // the two closing stores are written on both paths: once behind this block loses the match
                // compared with 1, as the original does (a truth test loses the match)
                if (DAT_TileMapState.advanceMoatDigProgress(DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget)
                    == 1) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
                return;
            }
            // the tile is dug or occupied
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        }
        case OpenSHC::Map::Units::States::USSP_FILLING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_FILL_MOAT: {
            // filling a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FILL_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            int digY
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
            int digX = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                           .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            if (!DAT_ViewportRenderState.xyAreValid(digX, digY)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            int tile = DAT_ViewportRenderState.translationMatrix[digY].addXgetTile + digX;
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine);
            if (DAT_DirectionAlgorithmState.orientation != 15) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection
                    = (short)DAT_DirectionAlgorithmState.orientation;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_MOAT_DIG);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .fillMoat[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_MOAT) == 0) {
                // the moat is already filled
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
                return;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            int moatOwner = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                int const ownedMoat = DAT_TileMapState.returnOwnedMoatAtTile(tile);
                moatOwner = DAT_TileMapState.moats[ownedMoat].owner;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            // compared with 1, as the original does (a truth test loses the match)
            if (DAT_TileMapState.removeMoat(DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile)
                != 1) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
            if (!DAT_TribesState.moveUnitToBehaviorTarget(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            }
            // warn the player that the enemy fills their moat
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID
                && timeGetTime() - DWORD_00ee1050 > 180000 && moatOwner == DAT_GameSynchronyState.currentPlayerSlotID) {
                // "General_Warning11.wav"
                DAT_SFXState.playWAVSFX(s_General_Warning11_wav_005abe28);
                DWORD_00ee1050 = timeGetTime();
            }
            return;
        }
        case OpenSHC::Map::Units::States::USSP_CHEERING:
            // cheering
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 10;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                DAT_UnitsState.setUnitFacingDirectionBasedOnBuilding(
                    DAT_CurrentUnitSlotID, DAT_GameState.mapAndTime.signpostIDs[0]);
            }
            if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanCheer1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanCheer2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 477
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            }
            return;
        case OpenSHC::Map::Units::States::USSP_IDLING_ALERT:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            if ((DAT_CurrentUnitSlotID & 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanIdle5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanIdle6[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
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
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            return;
        case OpenSHC::Map::Units::States::USSP_IDLING_RELAXED: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            int variant = DAT_CurrentUnitSlotID & 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 10;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            if (variant == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (variant == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (variant == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanIdle3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .spearmanIdle4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 561;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 560;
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
            return;
        }
        case OpenSHC::Map::Units::States::US_DEATH_02: {
            // falling off a wall
            int direction = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4;
            int groundHeight = DAT_TileMapState.HeightLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile];
            if (direction >= 8) {
                direction -= 8;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .deathFallingOffWall[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = direction + 977 + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 3) {
                int drop = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber - 3;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight > drop + groundHeight) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight -= (short)drop;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight = (short)groundHeight;
                }
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 648;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 624;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Slow[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 600;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 576;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Slow[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 624;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 600;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown <= 32) {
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
            return;
        }
    }

}
}
