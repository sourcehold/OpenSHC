#include "../Units.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0056E5B0
    // FUNCTION: STRONGHOLDCRUSADER 0x0056E190
    void Units::UpdateJester()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        // declared here: the original zeroes its register in the first block
        int gfxBase = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].hopMovementType = 0;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].blockedWaitCountdown > 1) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        OpenSHC::Map::Units::States::UnitState_JesterShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester;
        // one else-if chain whose arms fall out: a return closing each state loses the match
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                    = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
        } else if (state == OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP) {
            // walking back to the keep
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.jester
                = OpenSHC::Map::Units::States::USJE_RESTING_IN_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USJE_RESTING_IN_KEEP) {
            // inside the keep, choosing the next outing
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 400) {
                return;
            }
            int const nearbyUnit = DAT_UnitsState.findEligibleUnitByTimeAndLocation(DAT_CurrentUnitSlotID, owner,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, 0, 0);
            int const inn
                = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(owner, OpenSHC::Map::Buildings::BT_INN);
            int const roll = SEC_RNG.currentNumber2 & 7;
            if (roll <= 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.jester
                    = OpenSHC::Map::Units::States::USJE_HOPPING_AROUND;
            } else if (roll <= 4 && inn != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.jester
                    = OpenSHC::Map::Units::States::USJE_GOING_TO_INN;
            } else if (nearbyUnit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.jester
                    = OpenSHC::Map::Units::States::USJE_GOING_TO_TEASE_PERSON;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                    = (short)nearbyUnit;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    = DAT_UnitsState.units[nearbyUnit].uid;
            } else {
                // the first arm's store again: the original has it once, the compiler merges the two
                // (one arm for both cases loses the match)
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.jester
                    = OpenSHC::Map::Units::States::USJE_HOPPING_AROUND;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::USJE_HOPPING_AROUND) {
            // wandering around
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopFrame16 <= 3
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopFrame16 >= 12) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 6;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].hopMovementType = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (!DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 0, 0, 1)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                        = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                return;
            }
            if (DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester = OpenSHC::Map::Units::States::USJE_JUGGLING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            }
        } else if (state == OpenSHC::Map::Units::States::USJE_JUGGLING) {
            // juggling
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jesterJuggle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 10) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                    = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester = OpenSHC::Map::Units::States::USJE_HOPPING_AROUND;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USJE_GOING_TO_TEASE_PERSON) {
            // walking up to someone to entertain them
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState
                            .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                            .x,
                        DAT_UnitsState
                            .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                            .y,
                        0)) {
                    DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                        = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed
                = 4 - DAT_UnitsState.units[DAT_CurrentUnitSlotID].currentIndexInPathPlan;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed < 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            }
            int const target
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (target == 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    != DAT_UnitsState.units[target].uid) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress < 8) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                    = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_UnitsState.units[target].x,
                DAT_UnitsState.units[target].y);
            if (DAT_DirectionAlgorithmState.distanceHigh < 5) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                    = OpenSHC::Map::Units::States::USJE_TEASING_PERSON;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
        } else if (state == OpenSHC::Map::Units::States::USJE_TEASING_PERSON) {
            // performing for someone
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress < 8) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
                return;
            }
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .jesterPerform1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                gfxBase = 433;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .jesterPerform2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                gfxBase = 433;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .jesterJuggle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                gfxBase = 129;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .jesterPerform3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                gfxBase = 433;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + gfxBase;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + gfxBase - 8
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit < 5) {
                int const nearbyUnit = DAT_UnitsState.findEligibleUnitByTimeAndLocation(DAT_CurrentUnitSlotID, owner,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, 1, 0);
                if (nearbyUnit != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                        = OpenSHC::Map::Units::States::USJE_GOING_TO_TEASE_PERSON;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = (short)nearbyUnit;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_UnitsState.units[nearbyUnit].uid;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USJE_GOING_TO_INN) {
            // walking to the inn
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const inn
                    = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(owner, OpenSHC::Map::Buildings::BT_INN);
                if (inn != 0) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[inn].buildingEntryX,
                        DAT_BuildingsState.buildings[inn].buildingEntryY, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                        = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.jester
                = OpenSHC::Map::Units::States::USJE_STAYING_IN_INN;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USJE_STAYING_IN_INN) {
            // drinking in the inn
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 500) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.jester
                = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                    = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 16) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0) {
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 2);
        } else if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jesterPerform1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 433;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 425
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 432;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 408;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 408;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 384;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.jester
                = OpenSHC::Map::Units::States::USJE_RETURNING_TO_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
