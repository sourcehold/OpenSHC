#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/TIME_LastGhostSoundMoment.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00543FA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00543B80
    void Units::UpdateGhost()
    {
        int const unitID = DAT_CurrentUnitSlotID;
        // read once, through the slot: the original keeps it in a register up to the first call
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_GameState.playerDataArray[owner].nonInteractiveCitizenCount++;
        DAT_UnitsState.units[unitID].isSelectable_OR_matchTime = 0;
        DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 0;
        OpenSHC::Map::Units::States::UnitState_GhostShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ghost;
        if (state == OpenSHC::Map::Units::States::USGH_FADING_IN) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown--;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown < 22) {
                DAT_UnitsState.units[unitID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ghost = OpenSHC::Map::Units::States::USGH_HAUNTING;
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USGH_HAUNTING) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.units[unitID].movementSpeed = 2;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const building = DAT_BuildingsState.findNextReachableDefensiveBuildingForPlayer(owner,
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y,
                    DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = building;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[building].defensePointX,
                    DAT_BuildingsState.buildings[building].defensePointY, 0);
                if (timeGetTime() - TIME_LastGhostSoundMoment > 30000) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_GHOST);
                    TIME_LastGhostSoundMoment = timeGetTime();
                }
                // from here to the end of the state through the slot: the original reads it again after the calls
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker >= 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                = DAT_UnitPropertiesDefinedData
                      .field_0x11a6c[DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker]
                + 22;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
            DAT_UnitsState.units[unitID].loopAnimationType = 0;
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[unitID].state.ghost = OpenSHC::Map::Units::States::USGH_VANISHING;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USGH_VANISHING) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        DAT_UnitsState.units[unitID].state.ghost = OpenSHC::Map::Units::States::USGH_FADING_IN;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
