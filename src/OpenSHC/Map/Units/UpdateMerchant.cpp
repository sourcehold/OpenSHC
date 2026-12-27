#include "../Units.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00541AD0
    // FUNCTION: STRONGHOLDCRUSADER 0x005416B0
    void Units::UpdateMerchant()
    {
        int const unitID = DAT_CurrentUnitSlotID;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 1;
        OpenSHC::Map::Units::States::UnitState_MerchantShort const state = DAT_UnitsState.units[unitID].state.merchant;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_UnitsState.units[unitID].gfxNumber = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            int const marketplace = DAT_GameState.playerDataArray[DAT_GameState.mapAndTime.traderVisitsPlayer]
                                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                                        .id;
            if (DAT_BuildingsState.buildingIsAccessible(marketplace, 1) != 0) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[marketplace].buildingEntryX,
                    DAT_BuildingsState.buildings[marketplace].buildingEntryY, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.merchant
                    = OpenSHC::Map::Units::States::USMR_GOING_TO_MARKETPLACE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMR_GOING_TO_MARKETPLACE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = DAT_TroopValueState.attackInfo.aiTroops > 1;
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_GameState.activateTraderState();
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.merchant
                    = OpenSHC::Map::Units::States::USMR_TRADING_AT_MARKETPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMR_TRADING_AT_MARKETPLACE) {
            DAT_UnitsState.units[unitID].gfxNumber = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            if (DAT_GameState.mapAndTime.traderState == 1) {
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType = -2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.merchant
                    = OpenSHC::Map::Units::States::USMR_GOING_HOME;
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
                DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMR_GOING_HOME) {
            if (DAT_UnitsState.units[unitID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_GameState.mapAndTime.signpostsMapEdge[0][0].x,
                    DAT_GameState.mapAndTime.signpostsMapEdge[0][0].y, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = DAT_TroopValueState.attackInfo.aiTroops > 1;
            // through a pointer, so these two stores come after the stateBasedSpeed store as in the original
            Unit* const unit = &DAT_UnitsState.units[DAT_CurrentUnitSlotID];
            unit->gfxNumber = 1;
            unit->loopAnimationType = 16;
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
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
        if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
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
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic;
                if (DAT_UnitsState.units[unitID].engineerManningSiegeStateRef_checkType > 0) {
                    DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
                }
                DAT_BuildingsState.updateBuildingSignpostCounter(DAT_UnitsState.units[unitID].workplaceBuildingID_1, 2);
            }
            return;
        }
        DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
