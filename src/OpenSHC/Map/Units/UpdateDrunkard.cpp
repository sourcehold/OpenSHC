#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00567740
    // FUNCTION: STRONGHOLDCRUSADER 0x00567320
    void Units::UpdateDrunkard()
    {
        int const unitID = DAT_CurrentUnitSlotID;
        DAT_GameState.playerDataArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner].drunkardCount += 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 0;
        if (DAT_UnitsState.units[unitID].blockedWaitCountdown > 1) {
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        OpenSHC::Map::Units::States::UnitState_DrunkardShort const state = DAT_UnitsState.units[unitID].state.drunkard;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            return;
        }
        if (state == OpenSHC::Map::Units::States::USDR_STAGGERING_AROUND) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[unitID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (!DAT_UnitsState.planRandomWalkForUnit(unitID, 0, 0, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = (SEC_RNG.currentNumber2 & 3) + 6;
                return;
            }
            if (DAT_UnitsState.hasUnitStoppedMoving(unitID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.drunkard
                    = OpenSHC::Map::Units::States::USDR_SWAYING_IN_PLACE;
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USDR_SWAYING_IN_PLACE) {
            DAT_UnitsState.units[unitID].animationSpeed = 4;
            DAT_UnitsState.units[unitID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .drunkardIdle1[DAT_UnitsState.units[unitID].animationCycleNumber];
                if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 256;
                }
            } else {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                    DAT_UnitsState.units[unitID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .drunkardIdle2[DAT_UnitsState.units[unitID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                    DAT_UnitsState.units[unitID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .drunkardIdle3[DAT_UnitsState.units[unitID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[unitID].gfxNumber
                        = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 121
                        + DAT_UnitsState.units[unitID].animationFrame * 8;
                }
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].substate += 1;
                if (DAT_UnitsState.units[unitID].substate > 2) {
                    DAT_UnitsState.units[unitID].substate = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                DAT_UnitsState.units[unitID].resourceToDeposit += 1;
                // >= 6 gives the original's setl (< 6 with the arms swapped: quick_diff 1.0000 -> 0.9848)
                if (DAT_UnitsState.units[unitID].resourceToDeposit >= 6) {
                    DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                } else {
                    DAT_UnitsState.units[unitID].state.drunkard = OpenSHC::Map::Units::States::USDR_STAGGERING_AROUND;
                }
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USDR_TURNING_INTO_PEASANT) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
            DAT_UnitsState.units[unitID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_PEASANT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateAfterTypeChange.peasant
                = OpenSHC::Map::Units::States::USP_CHOOSING_CAMPFIRE_SPOT;
            DAT_UnitsState.units[unitID].buildingID = 0;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[unitID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .civilianMeleeAttack[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected - 7
                    + DAT_UnitsState.units[unitID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.resumeMovementIfNoAttackTarget(unitID);
            }
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(unitID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            DAT_UnitsState.units[unitID].updateTickTracker = 0;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown += 1;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker += 1;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 32) {
                DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitID);
    }

}
}
