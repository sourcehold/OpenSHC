#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DWORD_00ee1058.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0056B500
    // FUNCTION: STRONGHOLDCRUSADER 0x0056B0E0
    void Units::UpdateLion()
    {
        int const unitID = DAT_CurrentUnitSlotID;
        int const tribe = DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID;
        DAT_GameState.mapAndTime.lionCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 0
            && DAT_UnitsState.units[unitID].state.generic != OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown--;
        }
        if (DAT_UnitsState.units[unitID].huntCooldown != 0) {
            DAT_UnitsState.units[unitID].huntCooldown--;
        }
        if (DAT_TribesState.tribes[tribe].isEnraged != 0) {
            DAT_UnitsState.units[unitID].huntCooldown = 0;
            DAT_TribesState.tribes[tribe].unknownBool02 = 0;
        }
        OpenSHC::Map::Units::States::UnitStateShort const state = DAT_UnitsState.units[unitID].state.generic;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_UnitsState.units[unitID].loopAnimationType = 0;
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                DAT_CurrentUnitSlotID, DAT_TribesState.tribes[tribe].selectionTargetUnitID);
            // hungry lions search for prey in a growing radius
            int slot = DAT_CurrentUnitSlotID;
            int prey = 0;
            if (DAT_UnitsState.units[slot].huntCooldown == 0 && DAT_TribesState.tribes[tribe].unknownBool02 == 0) {
                if (DAT_TribesState.tribes[tribe].isEnraged != 0) {
                    prey = DAT_UnitsState.findClosestAnimalStoreResult(OpenSHC::Map::Units::LNHT_ENRAGED_SEARCH_RADIUS,
                        TRUE, DAT_UnitsState.units[slot].x, DAT_UnitsState.units[slot].y);
                    slot = DAT_CurrentUnitSlotID;
                } else {
                    DAT_TribesState.tribes[tribe].hungerCounter++;
                    if (DAT_TribesState.tribes[tribe].hungerCounter >= OpenSHC::Map::Units::LNHT_STARVING_TICKS) {
                        prey = DAT_UnitsState.findClosestAnimalStoreResult(
                            OpenSHC::Map::Units::LNHT_STARVING_SEARCH_RADIUS, TRUE, DAT_UnitsState.units[slot].x,
                            DAT_UnitsState.units[slot].y);
                        slot = DAT_CurrentUnitSlotID;
                    } else if (DAT_TribesState.tribes[tribe].hungerCounter >= OpenSHC::Map::Units::LNHT_HUNGRY_TICKS) {
                        prey = DAT_UnitsState.findClosestAnimalStoreResult(
                            OpenSHC::Map::Units::LNHT_HUNGRY_SEARCH_RADIUS, FALSE, DAT_UnitsState.units[slot].x,
                            DAT_UnitsState.units[slot].y);
                        slot = DAT_CurrentUnitSlotID;
                    }
                }
            }
            if (!DAT_UnitsState.tryAttackUnitID(slot, prey)) {
                DAT_UnitsState.units[slot].state.generic = OpenSHC::Map::Units::States::US_LIE_DOWN;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STOP_WALKING) {
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[unitID].stepProgress >= 8) {
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            if (DAT_UnitsState.units[unitID].substate == 100) {
                DAT_UnitsState.units[unitID].movementSpeed = 20;
                DAT_UnitsState.units[unitID].loopAnimationType = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 7) + 1;
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lionStandUp[DAT_UnitsState.units[unitID].animationCycleNumber];
                if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                    DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitsState.units[unitID].substate = DAT_UnitsState.units[unitID].fixedRng & 1;
                    return;
                }
                DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 368;
                return;
            }
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            if (DAT_TribesState.tribes[tribe].predatorNearby != 0) {
                DAT_UnitsState.units[unitID].movementSpeed = 1;
                DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker = 0;
                DAT_UnitsState.units[unitID].stateBasedSpeed = 2;
                DAT_UnitsState.units[unitID].animationSheetFrameOffset = 129;
            } else {
                DAT_UnitsState.units[unitID].movementSpeed = 3;
                DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
                DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            }
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[unitID].substate = DAT_UnitsState.units[unitID].fixedRng & 1;
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_CHASE_PREY) {
            // chasing prey
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.units[unitID].movementSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[unitID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                short const target = DAT_UnitsState.units[unitID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                int const prey = target;
                if (target != 0) {
                    if (DAT_UnitsState.units[unitID]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                            == DAT_UnitsState.units[prey].uid
                        && DAT_UnitsState.units[prey].dying == 0 && DAT_UnitsState.units[prey].isHidden == 0) {
                        if (!DAT_UnitsState.setDestinationForUnit(
                                DAT_CurrentUnitSlotID, DAT_UnitsState.units[prey].x, DAT_UnitsState.units[prey].y, 0)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = 0;
                        }
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = 0;
                    }
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].chasedEnemyUnitID = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].currentIndexInPathPlan <= 4
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].totalSizeOfPathPlan > 8) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[unitID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[unitID].animationCycleNumber > 50) {
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .lionMelee[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationCycleNumber == 1
                && DAT_UnitsState.units[unitID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, OpenSHC::DE::SHCDE::FX_LION_ATTACK);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].huntCooldown = OpenSHC::Map::Units::LNHT_COOLDOWN_TICKS;
            DAT_TribesState.tribes[tribe].hungerCounter = 0;
            // "Lions are attacking" at most every 90 seconds
            if (timeGetTime() - DWORD_00ee1058 <= 90000) {
                return;
            }
            int const victim = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID;
            if (victim == 0) {
                return;
            }
            if (DAT_UnitsState.units[victim].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            // "General_Warning17.wav"
            DAT_SFXState.playWAVSFX(s_General_Warning17_wav_005abe40);
            DWORD_00ee1058 = timeGetTime();
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_ANIMAL_IDLE_ALERT) {
            DAT_UnitsState.units[unitID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 2;
            DAT_UnitsState.units[unitID].gfxNumber = 696;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3c2 = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .lionIdle[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber
                    += DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 32;
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[unitID].gfxNumber
                += DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected - 8
                + DAT_UnitsState.units[unitID].animationFrame * 8;
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_LIE_DOWN) {
            DAT_UnitsState.units[unitID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 3;
            DAT_UnitsState.units[unitID].gfxNumber = 368;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3c2 = 0;
            int frame;
            if (DAT_UnitsState.units[unitID].seated == 0) {
                frame = (char)DAT_UnitPropertiesDefinedData.animationFrames
                            .lionLieDown[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else {
                frame = (char)DAT_UnitPropertiesDefinedData.animationFrames
                            .lionLying[DAT_UnitsState.units[unitID].animationCycleNumber];
            }
            DAT_UnitsState.units[unitID].animationFrame = frame;
            if (frame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber += 24;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber += frame;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[unitID].substate++;
            if (DAT_UnitsState.units[unitID].substate > 1) {
                DAT_UnitsState.units[unitID].substate = 0;
            }
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            DAT_UnitsState.units[unitID].seated = 1;
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_206) {
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 2;
            DAT_UnitsState.units[unitID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber = 440;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_CORPSE;
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 416;
            }
            if (DAT_UnitsState.units[unitID].animationCycleNumber == 1
                && DAT_UnitsState.units[unitID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_LION_DIE);
            }
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 416;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_CORPSE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 392;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_LION_DIE);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_CORPSE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 50) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 32) {
                DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
