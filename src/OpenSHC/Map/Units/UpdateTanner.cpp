#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00559CF0
    // FUNCTION: STRONGHOLDCRUSADER 0x005598D0
    void Units::UpdateTanner()
    {
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USTN_WAITING_FOR_COW;
        OpenSHC::Map::Units::States::UnitState_TannerShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                    = OpenSHC::Map::Units::States::USTN_GOING_TO_WORKPLACE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                = OpenSHC::Map::Units::States::USTN_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USTN_WAITING_FOR_COW) {
            // idling in the workshop
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .tannerIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 103) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .tannerIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 104) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .tannerIdle3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 105) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .tannerIdle4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .tannerIdle5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 3
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 11)) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_SHARPEN);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 368;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 352;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            int const idle = DAT_UnitHasBecomeIdle;
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, idle, 0)) {
                return;
            }
            if (idle == 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 103;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 103) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 104;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 104) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 105;
            } else {
                // a ternary: the original picks the substate without a branch
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate != 105 ? 102 : 122;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .resources[OpenSHC::Game::Resources::RT_PARTIALSTONE]
                > 0) {
                // there are still hides to work on
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.tanner
                    = OpenSHC::Map::Units::States::USTN_LOADING_HIDE;
                return;
            }
            int const cow
                = DAT_UnitsState.findNearestIdleCowForPlayer(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
            if (cow == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)cow;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                = DAT_UnitsState.units[cow].uid;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner = OpenSHC::Map::Units::States::USTN_GETTING_COW;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USTN_GETTING_COW) {
            // walking to the cow
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const cow
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                if (cow == 0
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        != DAT_UnitsState.units[cow].uid) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                } else {
                    DAT_UnitsState.setDestinationForUnit(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[cow].x, DAT_UnitsState.units[cow].y, 0);
                    DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 2);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            int const cow
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (cow != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    == DAT_UnitsState.units[cow].uid
                && DAT_UnitsState.units[cow].state.cow == OpenSHC::Map::Units::States::USCW_GRAZING) {
                // lead the cow to the workshop
                if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                        = OpenSHC::Map::Units::States::USTN_RETURNING_WITH_COW;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_UnitsState.units[cow].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = (short)DAT_CurrentUnitSlotID;
                    DAT_UnitsState.units[cow]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].uid;
                    DAT_UnitsState.units[cow].state.cow = OpenSHC::Map::Units::States::USCW_FOLLOWING_TANNER;
                    DAT_UnitsState.setDestinationForUnit(cow, DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                    DAT_UnitsState.changeDestinationByAmount(cow, 2);
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                return;
            }
            if (DAT_UnitsState.findNearestIdleCowForPlayer(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
        } else if (state == OpenSHC::Map::Units::States::USTN_RETURNING_WITH_COW) {
            // leading the cow to the workshop
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                = OpenSHC::Map::Units::States::USTN_SLAUGHTERING_COW;
            int const cow
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[cow].x, DAT_UnitsState.units[cow].y);
            if (DAT_DirectionAlgorithmState.orientation == OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection < OpenSHC::Map::Enums::CD_UPPER_LIMIT) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection -= OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        } else if (state == OpenSHC::Map::Units::States::USTN_SLAUGHTERING_COW) {
            // slaughtering the cow
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .tannerSlaughterCow[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 128;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 120
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 8) {
                int const cow
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                if (cow != 0) {
                    DAT_UnitsState.units[cow].state.cow = OpenSHC::Map::Units::States::USCW_BEING_SLAUGHTERED;
                }
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_COW_SLAUGHTER);
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_BuildingsState.addResourceToStockpile(DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1,
                DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].uid,
                OpenSHC::Game::Resources::RT_PARTIALSTONE, 3, 3, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.tanner
                = OpenSHC::Map::Units::States::USTN_LOADING_HIDE;
        } else if (state == OpenSHC::Map::Units::States::USTN_GOING_TO_WORKPLACE) {
            // walking to the workshop
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (OpenSHC::Map::Units::UpdateWorker_ConsiderTakingABreak(DAT_CurrentUnitSlotID)) {
                    return;
                }
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                = OpenSHC::Map::Units::States::USTN_WAITING_FOR_COW;
        } else if (state == OpenSHC::Map::Units::States::USTN_TANNING_HIDE) {
            // the armour is finished
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            if (DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 1)
                == 0) {
                return;
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 0);
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                = (short)OpenSHC::Map::Units::ComputeGoodsProduced(
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_TANNER, TRUE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.tanner
                = OpenSHC::Map::Units::States::USTN_AWAITING_STORE_SPACE;
        } else if (state == OpenSHC::Map::Units::States::USTN_LOADING_HIDE) {
            // tanning
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                < OpenSHC::Map::Units::WSWT_WORKSHOP_ITEM) {
                DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 3);
                return;
            }
            int const workshop = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            int const workshopUID = DAT_BuildingsState.buildings[workshop].uid;
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    workshop, workshopUID, OpenSHC::Game::Resources::RT_PARTIALSTONE)
                > 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    workshop, workshopUID, OpenSHC::Game::Resources::RT_PARTIALSTONE, -1, 48, 1);
                DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 2);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                    = OpenSHC::Map::Units::States::USTN_TANNING_HIDE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
        } else if (state == OpenSHC::Map::Units::States::USTN_AWAITING_STORE_SPACE) {
            // leaving the workshop with the armour
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 225;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 10) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            int const armory = DAT_BuildingsState.getArmoryWithSpaceLeft(0, OpenSHC::Game::Resources::RT_LEATHERARMOR,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit);
            if (armory == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::PlayArmoryIsFullWarning();
            }
            if (DAT_BuildingsState.buildingIsAccessible(armory, 1) == 0) {
                return;
            }
            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[armory].buildingEntryX,
                    DAT_BuildingsState.buildings[armory].buildingEntryY, 0)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)armory;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[armory].uid;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                = OpenSHC::Map::Units::States::USTN_TAKING_ARMOR_TO_ARMORY;
        } else if (state == OpenSHC::Map::Units::States::USTN_TAKING_ARMOR_TO_ARMORY) {
            // carrying the armour to the armory
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 225;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 5) {
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            if (DAT_BuildingsState.getArmoryWithSpaceLeft(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    OpenSHC::Game::Resources::RT_LEATHERARMOR, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, 1)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_LEATHERARMOR, 1,
                    OpenSHC::Map::Units::STRC_ARMORY_WEAPON, 1);
                DAT_GameSynchronyState.finalResults
                    .finalWeaponsProduced[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_WEAPON);
            } else {
                int const armory = DAT_BuildingsState.getArmoryWithSpaceLeft(0,
                    OpenSHC::Game::Resources::RT_LEATHERARMOR, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit);
                if (DAT_BuildingsState.buildingIsAccessible(armory, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)armory;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[armory].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[armory].buildingEntryX,
                        DAT_BuildingsState.buildings[armory].buildingEntryY, 0);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
            if (OpenSHC::Map::Units::ConsiderHavingABreakNow(
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::States::USTN_GOING_TO_WORKPLACE)) {
                return;
            }
            if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                    = OpenSHC::Map::Units::States::USTN_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType <= 0) {
                return;
            }
            DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .civilianMeleeAttack[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 7
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 392;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 368;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_03) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 416;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 392;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 440;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 416;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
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
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .workerLossCountdown = OpenSHC::Map::Units::WPWL_COUNTDOWN_TICKS;
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.tanner
                = OpenSHC::Map::Units::States::USTN_WAITING_FOR_COW;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
