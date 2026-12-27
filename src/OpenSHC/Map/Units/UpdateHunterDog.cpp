#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0056BD90
    // FUNCTION: STRONGHOLDCRUSADER 0x0056B970
    void Units::UpdateHunterDog()
    {
        int const kennel = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_GameState.playerDataArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner].nonInteractiveCitizenCount++;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].blockedWaitCountdown > 1) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        if (kennel == 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (DAT_BuildingsState.buildings[kennel].uid
            != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (DAT_BuildingsState.buildings[kennel].sleeping) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (DAT_BuildingsState.buildings[kennel].workerID[0] == 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else {
            DAT_BuildingsState.buildings[kennel].numberOfAnimals++;
        }
        // the dog follows the hunter of its hut
        int const hunter = DAT_BuildingsState.buildings[kennel].workerID[0];
        if (DAT_UnitsState.units[hunter].uid != DAT_BuildingsState.buildings[kennel].workerUID[0]) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
        }
        OpenSHC::Map::Units::States::UnitState_HunterDogShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog;
        // one chain whose arms fall out of it: with a block per state that returns, the match is lost
        if (state == OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 409;
            }
            if ((SEC_RNG.currentNumber2 & 3) == 0) {
                if (DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 3, 1, 1)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_WANDER_RANDOMLY;
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_ANIMAL_FRIGHTENED) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_SITTING_AT_HUT;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_COWERING_FROM_ENEMY;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_SITTING_AT_HUT;
            }
        } else if (state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            // sniffing around
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 14;
            if (DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
                return;
            }
            if (DAT_UnitsState.units[hunter].state.hunter != OpenSHC::Map::Units::States::USH_APPROACHING_DEER
                && DAT_UnitsState.units[hunter].state.hunter != OpenSHC::Map::Units::States::USH_AIMING_AT_TARGET
                && DAT_UnitsState.units[hunter].state.hunter != OpenSHC::Map::Units::States::USH_SHOOTING_AT_TARGET
                && DAT_UnitsState.units[hunter].state.hunter != OpenSHC::Map::Units::States::USH_WALKING_TO_CARCASS) {
                return;
            }
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress < 8) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_SNIFFING_BESIDE_HUNTER;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USHD_TROTTING_AFTER_HUNTER) {
            // trotting after the hunter
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_SNIFFING_BESIDE_HUNTER;
            }
        } else if (state == OpenSHC::Map::Units::States::USHD_RUNNING_AFTER_HUNTER) {
            // running after the hunter
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 14;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_SNIFFING_BESIDE_HUNTER;
            }
        } else if (state == OpenSHC::Map::Units::States::USHD_RUNNING_TO_KILL) {
            // running to the shot prey
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 14;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 2, 1, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_CIRCLING_KILL;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_DOG_BARK);
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
        } else if (state == OpenSHC::Map::Units::States::USHD_CIRCLING_KILL) {
            // circling the prey
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 14;
            if (!DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_WHIMPERING;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_DOG_WHIMPER);
                return;
            }
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_RETURNING_HOME;
        } else if (state == OpenSHC::Map::Units::States::USHD_RETURNING_HOME) {
            // returning to the hut
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 14;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_DOG_PANT);
        } else if (state == OpenSHC::Map::Units::States::USHD_SITTING_AT_HUT) {
            // sitting at the hut
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogSittingAtHut1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogSittingAtHut2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogSittingAtHut3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogSittingAtHut4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogSittingAtHut5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 408;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 4) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
            }
            if (DAT_UnitsState.units[hunter].state.hunter != OpenSHC::Map::Units::States::USH_APPROACHING_DEER) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_TROTTING_AFTER_HUNTER;
            DAT_UnitsState.setDestinationForUnit(
                DAT_CurrentUnitSlotID, DAT_UnitsState.units[hunter].x, DAT_UnitsState.units[hunter].y, 0);
            DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
        } else if (state == OpenSHC::Map::Units::States::USHD_SNIFFING_BESIDE_HUNTER) {
            // standing next to the hunter
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogBesideHunter1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogBesideHunter2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogBesideHunter3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogBesideHunter2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterDogBesideHunter1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 241;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 233
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            if (DAT_UnitsState.units[hunter].state.hunter == OpenSHC::Map::Units::States::USH_APPROACHING_DEER) {
                DAT_UnitsState.setDestinationForUnit(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[hunter].x, DAT_UnitsState.units[hunter].y, 0);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].totalSizeOfPathPlan > 8) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                        = OpenSHC::Map::Units::States::USHD_RUNNING_AFTER_HUNTER;
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_DOG_BARK);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                        = OpenSHC::Map::Units::States::USHD_TROTTING_AFTER_HUNTER;
                }
                DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                return;
            }
            if (DAT_UnitsState.units[hunter].state.hunter == OpenSHC::Map::Units::States::USH_AIMING_AT_TARGET
                || DAT_UnitsState.units[hunter].state.hunter == OpenSHC::Map::Units::States::USH_SHOOTING_AT_TARGET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_WAITING_WHILE_HUNTER_SHOOTS;
                return;
            }
            if (DAT_UnitsState.units[hunter].state.hunter == OpenSHC::Map::Units::States::USH_WALKING_TO_CARCASS) {
                int const prey = DAT_UnitsState.units[hunter].shootTargetedUnit;
                if (DAT_UnitsState.units[prey].uid
                        == DAT_UnitsState.units[hunter]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    && DAT_UnitsState.units[prey].dying != 0) {
                    DAT_UnitsState.setDestinationForUnit(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[prey].x, DAT_UnitsState.units[prey].y, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                        = OpenSHC::Map::Units::States::USHD_RUNNING_TO_KILL;
                    return;
                }
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_RETURNING_HOME;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
        } else if (state == OpenSHC::Map::Units::States::USHD_WHIMPERING) {
            // whimpering
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterDogWhimper[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 462;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 461;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_RETURNING_HOME;
        } else if (state == OpenSHC::Map::Units::States::USHD_WAITING_WHILE_HUNTER_SHOOTS) {
            // waiting while the hunter shoots
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterDogCower[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 369;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 361
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            // a chain whose arms fall out of it: with blocks that return here, the match is lost
            if (DAT_UnitsState.units[hunter].state.hunter == OpenSHC::Map::Units::States::USH_AIMING_AT_TARGET
                || DAT_UnitsState.units[hunter].state.hunter == OpenSHC::Map::Units::States::USH_SHOOTING_AT_TARGET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_WAITING_WHILE_HUNTER_SHOOTS;
            } else if (DAT_UnitsState.units[hunter].state.hunter
                == OpenSHC::Map::Units::States::USH_WALKING_TO_CARCASS) {
                int const prey = DAT_UnitsState.units[hunter].shootTargetedUnit;
                if (DAT_UnitsState.units[prey].uid
                        == DAT_UnitsState.units[hunter]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    && DAT_UnitsState.units[prey].dying != 0) {
                    DAT_UnitsState.setDestinationForUnit(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[prey].x, DAT_UnitsState.units[prey].y, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                        = OpenSHC::Map::Units::States::USHD_RUNNING_TO_KILL;
                    return;
                }
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_RETURNING_HOME;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
            }
        } else if (state == OpenSHC::Map::Units::States::USHD_COWERING_FROM_ENEMY) {
            // cowering
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterDogCower[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 369;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 361
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                    = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
            }
        } else if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterDogMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 241
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_DOG_DIE);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterDogDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 456;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 432;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterDogDeath2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 461;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 457;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunterDog
                = OpenSHC::Map::Units::States::USHD_CHOOSING_NEXT_ACTION;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
