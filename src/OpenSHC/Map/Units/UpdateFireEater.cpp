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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00549A70
    // FUNCTION: STRONGHOLDCRUSADER 0x00549650
    void Units::UpdateFireEater()
    {
        // one owner read for both PlayerData uses (the original computes the offset once)
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].nonInteractiveCitizenCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks++;
        OpenSHC::Map::Units::States::UnitState_FireEaterShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater;
        DAT_GameState.playerDataArray[owner].areCarnivalUnitsPresent = TRUE;
        // one chain whose arms fall out of it: with a block per state that returns, the match is lost
        if (state == OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.fireEater
                    = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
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
                switch (SEC_RNG.currentNumber2 % 3) {
                case 0:
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                        = OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_1;
                    break;
                case 1:
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                        = OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_2;
                    break;
                case 2:
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                        = OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_3;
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                    = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
            }
        } else if (state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                    = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
            }
        } else if (state == OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_1) {
            // states 2, 3 and 4 (the reload state): the three acts state 0 picks at random
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .fireEaterAct1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            // falls out of the chain instead of returning: states 2 and 3 share the reload state's copy of this tail
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                    = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 128;
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                        = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
                }
            }
        } else if (state == OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_2) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .fireEaterAct2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                    = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 145;
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                        = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
                }
            }
        } else if (state == OpenSHC::Map::Units::States::USFE_EATING_FIRE_ACT_3) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .fireEaterAct3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                    = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
                DAT_UnitHasBecomeIdle = 1;
                // the tail states 2 and 3 share: this copy keeps its return
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 161;
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                    = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .fireEaterDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 193;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 177;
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
                      .fireEaterDeath2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 217;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 193;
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireEater
                = OpenSHC::Map::Units::States::USFE_CHOOSING_NEXT_ACT;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
