#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

// frame-pointer omission off for this function only: the original never uses the frame pointer as a register here
#pragma optimize("y", off)

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005494B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00549090
    void Units::UpdateJuggler()
    {
        // one owner read for both PlayerData uses
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].nonInteractiveCitizenCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks++;
        OpenSHC::Map::Units::States::UnitState_JugglerShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler;
        DAT_GameState.playerDataArray[owner].areCarnivalUnitsPresent = TRUE;
        // one if/else chain: a returning block per state does not match
        if (state == OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = 0;
                return;
            }
            // leaves after ENTL_LIFETIME_TICKS updates
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks
                >= OpenSHC::Map::Units::ENTL_LIFETIME_TICKS) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                return;
            }
            // targetingType counts the steps of the performance
            switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType) {
            case 0:
                DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 2, 0, 1);
                DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 8);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_WANDER_RANDOMLY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                switch (SEC_RNG.currentNumber2 & 3) {
                case 0:
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                        = OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_1;
                    break;
                case 1:
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                        = OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_2;
                    break;
                case 2:
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                        = OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_3;
                    break;
                case 3:
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                        = OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_4_STARTING;
                    break;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType++;
                break;
            case 5:
                DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 1, 0, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_WANDER_RANDOMLY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = (SEC_RNG.currentNumber2 & 1) + 3;
                break;
            }
            SEC_RNG.nextRandomNumber2();
        } else if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 18;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
            }
        } else if (state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 18;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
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
            if (DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    == OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
            }
        } else if (state == OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_1) {
            // states 2 to 5: the four acts state 0 picks at random
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jugglerAct1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            // no return: states 2, 3 and 4 share the fire state's copy of this tail
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 144;
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                        = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                }
            }
        } else if (state == OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_2) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jugglerAct2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 144;
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                        = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                }
            }
        } else if (state == OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_3) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jugglerAct3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 162;
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                        = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                }
            }
        } else if (state == OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_4_STARTING) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jugglerAct4Start[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_4_FINISHING;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 144;
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_4_FINISHING;
            }
        } else if (state == OpenSHC::Map::Units::States::USJU_JUGGLING_ACT_4_FINISHING) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jugglerAct4End[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
                DAT_UnitHasBecomeIdle = 1;
                // the tail states 2, 3 and 4 share: this copy keeps its return
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 180;
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                    = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .jugglerDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 220;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 196;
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
                      .jugglerDeath2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 244;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 220;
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.juggler
                = OpenSHC::Map::Units::States::USJU_CHOOSING_NEXT_ACT;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

#pragma optimize("", on)

} // namespace Map
} // namespace OpenSHC
