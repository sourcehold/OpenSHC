#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0053BE00
    void Units::UpdateCamel()
    {
        // unitID where the original keeps the slot in a register, the slot global where it reads the slot again
        int const unitID = DAT_CurrentUnitSlotID;
        DAT_GameState.mapAndTime.field3168_0x2790++;
        int const tribe = DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        if (DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 0
            && DAT_UnitsState.units[unitID].state.generic != OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown--;
        }
        if (DAT_UnitsState.units[unitID].unknownBool01 != 0) {
            DAT_UnitsState.units[unitID].unknownBool01--;
        }
        UnitStateShort const state = DAT_UnitsState.units[unitID].state.generic;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[unitID].updateTickTracker <= 0) {
                DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                    unitID, DAT_TribesState.tribes[tribe].selectionTargetUnitID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_UNKNOWN_205;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            DAT_UnitsState.units[unitID].updateTickTracker--;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::US_UNKNOWN_120) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 20;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
                DAT_UnitsState.units[unitID].animationSpeed = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x73c4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 192;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 192;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_TribesState.tribes[tribe].predatorNearby != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 24;
            if (DAT_UnitsState.hasUnitReachedDestination(unitID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].substate = DAT_UnitsState.units[unitID].fixedRng & 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_205) {
            DAT_UnitsState.units[unitID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 6;
            DAT_UnitsState.units[unitID].field_0x3c2 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                = (int)(DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng + DAT_GameCore.mapTimeInTicks) % 20;
            // each arm tests its own frame: the original merges the two identical tests into one
            if (DAT_UnitsState.units[unitID].seated == 0) {
                DAT_UnitsState.units[unitID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x7398[DAT_UnitsState.units[unitID].animationCycleNumber];
                if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 192;
                }
            } else {
                if (DAT_UnitsState.units[unitID].substate == 0) {
                    DAT_UnitsState.units[unitID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                              .field_0x73f4[DAT_UnitsState.units[unitID].animationCycleNumber];
                } else if (DAT_UnitsState.units[unitID].substate == 1) {
                    DAT_UnitsState.units[unitID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                              .field_0x7464[DAT_UnitsState.units[unitID].animationCycleNumber];
                } else if (DAT_UnitsState.units[unitID].substate == 2) {
                    DAT_UnitsState.units[unitID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                              .field_0x74b4[DAT_UnitsState.units[unitID].animationCycleNumber];
                } else {
                    DAT_UnitsState.units[unitID].animationFrame
                        = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                              .field_0x7524[DAT_UnitsState.units[unitID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 192;
                }
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].substate++;
                if (DAT_UnitsState.units[unitID].substate > 3) {
                    DAT_UnitsState.units[unitID].substate = 0;
                }
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].seated = 1;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 4;
            DAT_UnitsState.units[unitID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, OpenSHC::DE::SHCDE::FX_CAMEL_DIE);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x99c[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 250;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_UNKNOWN_117;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 225;
            return;
        }
        if (DAT_UnitsState.checkIfCitizenUnitIsAliveBasedOnState(unitID)) {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x88c[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame == 17
                && DAT_UnitsState.units[unitID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, OpenSHC::DE::SHCDE::FX_HORSE_FALL);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 2
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_CAMEL_DIE);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 270;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_UNKNOWN_117;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 250;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_117) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 50) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 32) {
                DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitID);
    }

}
}
