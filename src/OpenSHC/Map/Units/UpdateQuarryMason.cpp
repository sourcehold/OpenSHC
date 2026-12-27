#include "../Units.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00550E70
    // FUNCTION: STRONGHOLDCRUSADER 0x00550A50
    void Units::UpdateQuarryMason()
    {
        int const unitID = DAT_CurrentUnitSlotID;
        int const workplace = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            DAT_UnitsState.units[unitID].movementSpeed = 1;
        }
        OpenSHC::Map::Units::States::UnitState_QuarryMasonShort const state
            = DAT_UnitsState.units[unitID].state.quarryMason;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[unitID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown -= 1;
                if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown < 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[unitID].isDisappearingUnk = 0;
                }
                return;
            }
            if (DAT_UnitsState.units[unitID].goToRallyPoint != 0) {
                DAT_UnitsState.units[unitID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryMason
                    = OpenSHC::Map::Units::States::USQM_GOING_TO_WORKPLACE;
                DAT_UnitsState.setDestinationForUnit(
                    unitID, DAT_UnitsState.units[unitID].targetX_2, DAT_UnitsState.units[unitID].targetY_2, 0);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQM_GOING_TO_WORKPLACE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            if (DAT_UnitsState.hasUnitReachedDestination(unitID)) {
                DAT_UnitsState.units[unitID].state.quarryMason = OpenSHC::Map::Units::States::USQM_WORKING_AT_QUARRY;
                DAT_UnitsState.commitUnitLocation(unitID);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQM_WORKING_AT_QUARRY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_BuildingsState.buildings[workplace].workers[DAT_UnitsState.units[unitID].workerIndex] = unitID;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[unitID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .quarryWorkerMelee[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 305;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 297
                    + DAT_UnitsState.units[unitID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.resumeMovementIfNoAttackTarget(unitID);
            }
            return;
        }
        // An else-if chain keeps the shared tail in the second arm (early returns: quick_diff 1.0000 -> 0.9507)
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .quarryWorkerDeath[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber = 280;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 256;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(unitID)) {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .quarryWorkerDeath[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[unitID].gfxNumber = 304;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 280;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown += 1;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker += 1;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                if (DAT_UnitsState.units[unitID].skipLossStatistic == 0) {
                    DAT_GameState.setLastEncounteredTroopUnit(DAT_UnitsState.units[unitID].owner, unitID);
                }
            }
            // The slot is read again here, as the original does (the workplace local: quick_diff 1.0000 -> 0.8536)
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .workerLossCountdown = OpenSHC::Map::Units::WPWL_COUNTDOWN_TICKS;
        } else {
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitID);
        }
    }

}
}
