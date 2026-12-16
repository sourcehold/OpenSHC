#include "../Units.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00541A30
    void Units::UpdateMerchantHorse()
    {
        int unitID = DAT_CurrentUnitSlotID;
        int const trader = DAT_UnitsState.units[DAT_CurrentUnitSlotID].traderHorsesTrader;
        if (DAT_UnitsState.units[trader].uid != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        }
        DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        UnitStateShort const state = DAT_UnitsState.units[unitID].state.generic;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
            DAT_UnitsState.units[unitID].field_0x30_animRelated = 16;
            DAT_UnitsState.commitUnitLocation(unitID);
            if (DAT_UnitsState.units[trader].state.generic == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk) {
                return;
            }
            if (DAT_UnitsState.units[trader].state.generic == OpenSHC::Map::Units::States::US_IDLEUnk) {
                DAT_UnitsState.setDestinationForUnit(unitID, DAT_UnitsState.units[trader].destinationX_2Unk,
                    DAT_UnitsState.units[trader].destinationY_2Unk, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker = 20;
                return;
            }
            if (DAT_UnitsState.units[trader].state.generic == OpenSHC::Map::Units::States::US_STATE_3Unk) {
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker = 20;
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_JESTER_ROAM_TO;
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType = -2;
                DAT_UnitsState.units[unitID].cachedState = OpenSHC::Map::Units::States::US_STATE_3Unk;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.resetUnitMovementState(unitID);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_IDLEUnk) {
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(unitID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                return;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_JESTER_ROAM_TO;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState = OpenSHC::Map::Units::States::US_STATE_2Unk;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STATE_2Unk) {
            DAT_UnitsState.units[unitID].gfxNumber = 1;
            DAT_UnitsState.units[unitID].field_0x30_animRelated = 16;
            if (DAT_GameState.mapAndTime.traderRelated2 == 1) {
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STATE_3Unk) {
            if (DAT_UnitsState.units[unitID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_GameState.mapAndTime.signpostsMapEdge[0][0].x,
                    DAT_GameState.mapAndTime.signpostsMapEdge[0][0].y, 0);
                unitID = DAT_CurrentUnitSlotID;
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
                DAT_UnitsState.units[unitID].field_0x30_animRelated = 16;
                DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            } else {
                DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
                DAT_UnitsState.units[unitID].field_0x30_animRelated = 16;
                DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            }
            if (DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[unitID].stateBasedSpeed = -1;
                return;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(unitID)) {
                DAT_GameState.resetTraderState();
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        if (DAT_UnitsState.checkIfCitizenUnitIsAliveBasedOnState(unitID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(unitID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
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
        if (state == OpenSHC::Map::Units::States::US_JESTER_ROAM_TO) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 0;
            } else if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 16) {
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState;
                if ((char)DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType > 0) {
                    DAT_UnitsState.commitUnitLocation(unitID);
                }
                DAT_BuildingsState.updateBuildingSignpostCounter(DAT_UnitsState.units[unitID].workplaceBuildingID_1, 2);
            }
            return;
        }
        DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitID);
    }

}
}
