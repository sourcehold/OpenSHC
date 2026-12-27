#include "../Units.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00540860
    // FUNCTION: STRONGHOLDCRUSADER 0x00540440
    void Units::UpdateHealer()
    {
        int owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].healerCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].blockedWaitCountdown > 1) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        OpenSHC::Map::Units::States::UnitState_HealerShort state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer;
        // one else-if chain whose arms fall out: a return closing each state loses the match
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                    = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
        } else if (state == OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY) {
            // returning to the apothecary
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
                if (cloud != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = (short)cloud;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_EntityState.entityArray[cloud].uid;
                    DAT_EntityState.entityArray[cloud].launchVelocity = -10000;
                } else {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    == OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
                if (cloud != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = (short)cloud;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_EntityState.entityArray[cloud].uid;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_EntityState.entityArray[cloud].launchVelocity = -10000;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.healer
                        = OpenSHC::Map::Units::States::USHL_INSIDE_APOTHECARY;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            // stop walking every HLR_CLOUD_CHECK_INTERVAL ticks when a plague cloud is near
            if (DAT_GameState.mapAndTime.totalGameTicks % OpenSHC::Map::Units::HLR_CLOUD_CHECK_INTERVAL == 0
                && DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID) != 0) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::USHL_INSIDE_APOTHECARY) {
            // inside the apothecary, choosing where to go
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                > OpenSHC::Map::Units::HLR_APOTHECARY_TICKS) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                int const random = SEC_RNG.currentNumber2 & 7;
                int cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
                if (cloud != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = (short)cloud;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_EntityState.entityArray[cloud].uid;
                    DAT_EntityState.entityArray[cloud].launchVelocity = -10000;
                } else if (random <= 3) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.healer
                        = OpenSHC::Map::Units::States::USHL_WANDERING;
                } else if (random <= 7) {
                    // always true behind `& 7`: the original tests it (a plain else loses the match)
                    int garden
                        = DAT_BuildingsState.pickARandomBuildingOfType(owner, OpenSHC::Map::Buildings::BT_GARDEN);
                    if (garden != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.healer
                            = OpenSHC::Map::Units::States::USHL_WANDERING_GARDENS;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)garden;
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.healer
                            = OpenSHC::Map::Units::States::USHL_WANDERING;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = ((SEC_RNG.currentNumber2 >> 8) & 7) + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker % 10 != 0) {
                return;
            }
            int cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
            if (cloud == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.healer
                = OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)cloud;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                = DAT_EntityState.entityArray[cloud].uid;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_EntityState.entityArray[cloud].launchVelocity = -10000;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
        } else if (state == OpenSHC::Map::Units::States::USHL_WANDERING) {
            // wandering around
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (!DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 2, 0, 1)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                return;
            }
            if (DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID)) {
                int cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
                if (cloud != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = (short)cloud;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_EntityState.entityArray[cloud].uid;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_EntityState.entityArray[cloud].launchVelocity = -10000;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit <= 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                            = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            if (DAT_GameState.mapAndTime.totalGameTicks % OpenSHC::Map::Units::HLR_CLOUD_CHECK_INTERVAL == 0
                && DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID) != 0) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::USHL_WANDERING_GARDENS) {
            // walking from garden to garden
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .buildingEntryX,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .buildingEntryY,
                    0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    == OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                int cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
                if (cloud != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        = (short)cloud;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_EntityState.entityArray[cloud].uid;
                    DAT_EntityState.entityArray[cloud].unitUID = DAT_UnitsState.units[DAT_CurrentUnitSlotID].uid;
                    DAT_EntityState.entityArray[cloud].launchVelocity = -10000;
                    DAT_EntityState.entityArray[cloud].unitID_healer = (short)DAT_CurrentUnitSlotID;
                    DAT_EntityState.assignPoisonCloudTargetEntity(cloud);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID
                    = (short)DAT_BuildingsState.findNextBuildingIDForOwnerAndType(owner,
                        OpenSHC::Map::Buildings::BT_GARDEN,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID);
                cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID == 0 || cloud != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            if (DAT_GameState.mapAndTime.totalGameTicks % OpenSHC::Map::Units::HLR_CLOUD_CHECK_INTERVAL == 0
                && DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID) != 0) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD) {
            // walking to the plague cloud
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int cloud
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                if (cloud == 0
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        != DAT_EntityState.entityArray[cloud].uid) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                        = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
                } else {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_EntityState.entityArray[cloud].xPosition, DAT_EntityState.entityArray[cloud].yPosition, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer = OpenSHC::Map::Units::States::USHL_CURING_PLAGUE;
        } else if (state == OpenSHC::Map::Units::States::USHL_CURING_PLAGUE) {
            // waving away the plague
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .healerWaveAwayPlague[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            int cloud = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (cloud != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    == DAT_EntityState.entityArray[cloud].uid) {
                DAT_EntityState.entityArray[cloud].animationFrame = 1016;
            }
            DAT_EntityState.refreshPoisonCloudNearUnit(DAT_CurrentUnitSlotID);
            DAT_GameState.playerDataArray[owner].eventPlagueHealerActivity
                += OpenSHC::Map::Units::HLR_PLAGUE_ACTIVITY_PER_CLOUD;
            cloud = DAT_EntityState.findNearestDiseaseCloudForHealer(DAT_CurrentUnitSlotID);
            if (cloud == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                = OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)cloud;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                = DAT_EntityState.entityArray[cloud].uid;
            DAT_EntityState.entityArray[cloud].launchVelocity = -10000;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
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
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .healerDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 280;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 256;
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .healerDeath2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 304;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 280;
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
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.healer
                = OpenSHC::Map::Units::States::USHL_GOING_TO_APOTHECARY;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
