#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00566B70
    // FUNCTION: STRONGHOLDCRUSADER 0x00566750
    void Units::UpdatePriest()
    {
        int unitID = DAT_CurrentUnitSlotID;
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        int const church = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_GameState.playerDataArray[owner].priestCount++;
        if (DAT_UnitsState.units[unitID].blockedWaitCountdown > 1) {
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        OpenSHC::Map::Units::States::UnitState_PriestShort const state = DAT_UnitsState.units[unitID].state.priest;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            if (DAT_UnitsState.units[unitID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown--;
                if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown >= 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[unitID].isDisappearingUnk = 0;
                return;
            }
            if (DAT_UnitsState.units[unitID].goToRallyPoint == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
            DAT_UnitsState.units[unitID].state.priest = OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH;
            DAT_UnitsState.units[unitID].destinationNeeded = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH) {
            // walking to the church
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[unitID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(
                    unitID, DAT_UnitsState.units[unitID].targetX_2, DAT_UnitsState.units[unitID].targetY_2, 0);
                unitID = DAT_CurrentUnitSlotID;
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            } else {
                DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            }
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(unitID)) {
                return;
            }
            int const churchType = DAT_BuildingsState.buildings[church].buildingType;
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[unitID].cachedState.priest = OpenSHC::Map::Units::States::USPR_INSIDE_CHURCH;
            DAT_UnitsState.units[unitID].updateTickTracker = 0;
            switch (churchType) {
            case OpenSHC::Map::Buildings::BT_CHAPEL:
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[church].x,
                    DAT_BuildingsState.buildings[church].y, OpenSHC::DE::SHCDE::FX_CHURCH1);
                break;
            case OpenSHC::Map::Buildings::BT_CHURCH:
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[church].x,
                    DAT_BuildingsState.buildings[church].y, OpenSHC::DE::SHCDE::FX_CHURCH2);
                break;
            case OpenSHC::Map::Buildings::BT_CATHEDRAL:
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[church].x,
                    DAT_BuildingsState.buildings[church].y, OpenSHC::DE::SHCDE::FX_CHURCH3);
                break;
            }
        } else if (state == OpenSHC::Map::Units::States::USPR_INSIDE_CHURCH) {
            // inside the church
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                <= OpenSHC::Map::Units::PRST_CHURCH_TICKS) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            int const target = DAT_UnitsState.selectNewBlessingTarget(unitID);
            int const inn = DAT_BuildingsState.findClosestInnBuildingID(DAT_CurrentUnitSlotID);
            int const random = SEC_RNG.currentNumber2 & 7;
            if (target != 0) {
                if (random > 0 || inn == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                        = OpenSHC::Map::Units::States::USPR_GOING_TO_BLESS;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = target;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_UnitsState.units[target].uid;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                        = OpenSHC::Map::Units::States::USPR_GOING_TO_INN;
                }
            } else {
                if (random > 1 || inn == 0) {
                    if (random <= 4) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                            = OpenSHC::Map::Units::States::USPR_GOING_TO_KEEP;
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                            = OpenSHC::Map::Units::States::USPR_PRAYING_OUTSIDE_CHURCH;
                    }
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                        = OpenSHC::Map::Units::States::USPR_GOING_TO_INN;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::USPR_PRAYING_OUTSIDE_CHURCH) {
            // praying in front of the church
            DAT_UnitsState.units[unitID].animationSpeed = 6;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[unitID].substate == 0) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestPray1[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else if (DAT_UnitsState.units[unitID].substate == 1) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestPray2[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else if (DAT_UnitsState.units[unitID].substate == 2) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestPray3[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else if (DAT_UnitsState.units[unitID].substate == 3) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestPray4[DAT_UnitsState.units[unitID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber = 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 256;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[unitID].cachedState.priest = OpenSHC::Map::Units::States::USPR_INSIDE_CHURCH;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USPR_GOING_TO_KEEP) {
            // walking to the campfire
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_GameState.playerDataArray[owner]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .xEntry,
                    DAT_GameState.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        - 1,
                    0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                = OpenSHC::Map::Units::States::USPR_VISITING_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USPR_VISITING_KEEP) {
            // preaching at the campfire
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(unitID, FALSE);
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker <= 200) {
                return;
            }
            DAT_UnitsState.units[unitID].updateTickTracker = 0;
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                = OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.resetUnitMovementState(unitID);
        } else if (state == OpenSHC::Map::Units::States::USPR_GOING_TO_BLESS) {
            // walking to the unit to bless
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.priest
                        = OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.priest
                    = OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_UnitsState.units[target].x,
                DAT_UnitsState.units[target].y);
            if (DAT_DirectionAlgorithmState.distanceHigh < OpenSHC::Map::Units::PRST_BLESSING_REACH) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.priest = OpenSHC::Map::Units::States::USPR_BLESSING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[target].blessedAmount = OpenSHC::Map::Units::PRST_BLESSING_DURATION;
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USPR_BLESSING) {
            // blessing
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(unitID, FALSE);
            if (DAT_UnitsState.units[unitID].stepProgress < 8) {
                DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[unitID].loopAnimationType = 16;
                return;
            }
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                unitID, DAT_UnitsState.units[unitID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 6;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestBless1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestBless2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestBless3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .priestBless4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                < OpenSHC::Map::Units::PRST_BLESSINGS_PER_OUTING) {
                int const target = DAT_UnitsState.selectNewBlessingTarget(DAT_CurrentUnitSlotID);
                if (target != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.priest
                        = OpenSHC::Map::Units::States::USPR_GOING_TO_BLESS;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = target;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_UnitsState.units[target].uid;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.priest
                = OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USPR_GOING_TO_INN) {
            // walking to the inn
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(unitID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const inn = DAT_BuildingsState.findClosestInnBuildingID(unitID);
                if (inn != 0) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[inn].buildingEntryX,
                        DAT_BuildingsState.buildings[inn].buildingEntryY, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.priest
                        = OpenSHC::Map::Units::States::USPR_PRAYING_OUTSIDE_CHURCH;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            }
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                = OpenSHC::Map::Units::States::USPR_INSIDE_INN;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USPR_INSIDE_INN) {
            // inside the inn
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(unitID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker <= 500) {
                return;
            }
            DAT_UnitsState.units[unitID].updateTickTracker = 0;
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.priest
                = OpenSHC::Map::Units::States::USPR_PRAYING_AFTER_INN;
            DAT_UnitsState.units[unitID].destinationNeeded = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.resetUnitMovementState(unitID);
        } else if (state == OpenSHC::Map::Units::States::USPR_PRAYING_AFTER_INN) {
            DAT_UnitsState.units[unitID].animationSpeed = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .priestPray4[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 256;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].state.priest = OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH;
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
        } else if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(unitID);
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown >= 32) {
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
                DAT_UnitsState.commitUnitLocation(unitID);
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(DAT_UnitsState.units[unitID].workplaceBuildingID_1, 2);
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 2;
            DAT_UnitsState.units[unitID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber = 296;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 272;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
            }
        } else {
            if (DAT_UnitsState.isUnitInDeathState(unitID)) {
                DAT_UnitsState.units[unitID].facingDirection = 0;
                DAT_UnitsState.units[unitID].animationSpeed = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                    DAT_UnitsState.units[unitID].gfxNumber = 320;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 296;
                }
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitsState.units[unitID].updateTickTracker = 0;
                }
            } else {
                DAT_UnitsState.units[unitID].state.priest = OpenSHC::Map::Units::States::USPR_GOING_TO_CHURCH;
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitID);
            }
        }
    }

}
}
