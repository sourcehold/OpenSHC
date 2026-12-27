#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00554920
    // FUNCTION: STRONGHOLDCRUSADER 0x00554500
    void Units::UpdateDairyFarmer()
    {
        int unitID = DAT_CurrentUnitSlotID;
        int const workplace = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USDF_WAITING_AT_DAIRY;
        OpenSHC::Map::Units::States::UnitState_DairyFarmerShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_BuildingsState.buildings[workplace].workers[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                = (short)DAT_CurrentUnitSlotID;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_GOING_TO_WORKPLACE;
            }
        } else if (state == OpenSHC::Map::Units::States::USDF_WAITING_AT_DAIRY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_BuildingsState.buildings[workplace].workers[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                = (short)DAT_CurrentUnitSlotID;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .dairyFarmerIdle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 769;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 768;
            }
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, DAT_UnitHasBecomeIdle, 0)) {
                return;
            }
            if (OpenSHC::Map::Units::CheckUnitProductionPaused(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_GOING_TO_WORKPLACE;
                return;
            }
            // a cow was milked
            if (DAT_BuildingsState.buildings[workplace].resources[OpenSHC::Game::Resources::RT_CHEESE] != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_AWAITING_STORE_SPACE;
                DAT_BuildingsState.buildings[workplace].resources[OpenSHC::Game::Resources::RT_CHEESE] = 0;
                DAT_BuildingsState.buildings[workplace].extraAnimationSprite4 = 0;
                return;
            }
            if (DAT_BuildingsState.buildings[workplace].dairyProductionStage < 3
                || DAT_BuildingsState.buildings[workplace].dairyProductionStage > 4) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_MILKING_COW;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::USDF_GOING_TO_WORKPLACE) {
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (OpenSHC::Map::Units::UpdateWorker_ConsiderTakingABreak(DAT_CurrentUnitSlotID)) {
                    return;
                }
                if (DAT_UnitsState.setDestinationForUnit(
                        unitID, DAT_UnitsState.units[unitID].targetX_2, DAT_UnitsState.units[unitID].targetY_2, 0)) {
                    unitID = DAT_CurrentUnitSlotID;
                    DAT_UnitsState.units[unitID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                        = OpenSHC::Map::Units::States::USDF_WAITING_AT_DAIRY;
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_WAITING_AT_DAIRY;
            }
        } else if (state == OpenSHC::Map::Units::States::USDF_MILKING_COW) {
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_BuildingsState.buildings[workplace].workers[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                = (short)DAT_CurrentUnitSlotID;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_BuildingsState.buildings[workplace].dairyProductionStage >= 3
                && DAT_BuildingsState.buildings[workplace].dairyProductionStage <= 4) {
                return;
            }
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_WAITING_AT_DAIRY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            }
        } else if (state == OpenSHC::Map::Units::States::USDF_AWAITING_STORE_SPACE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1265;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 10) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_CHEESE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (storage == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::WarnIfPlayersGranaryIsFull();
            }
            if (DAT_BuildingsState.buildingIsAccessible(storage, 1) == 0) {
                return;
            }
            if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[storage].buildingEntryX,
                    DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)storage;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_TAKING_GOODS_TO_STORE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                    = (short)OpenSHC::Map::Units::ComputeGoodsProduced(
                        DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_DAIRY_FARMER, TRUE);
            }
        } else if (state == OpenSHC::Map::Units::States::USDF_TAKING_GOODS_TO_STORE) {
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1265;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 5) {
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            if (DAT_BuildingsState.getResourceCountThatCanBeDeposited(
                    DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID, OpenSHC::Game::Resources::RT_CHEESE,
                    OpenSHC::Map::Units::STRC_GRANARY_FOOD)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_CHEESE, 1,
                    OpenSHC::Map::Units::STRC_GRANARY_FOOD, 1);
                DAT_GameSynchronyState.finalResults
                    .finalFoodProduced[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_FOOD);
            } else {
                int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                    OpenSHC::Game::Resources::RT_CHEESE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)storage;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                    if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                            DAT_BuildingsState.buildings[storage].buildingEntryX,
                            DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                    }
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit <= 0) {
                OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                    = OpenSHC::Map::Units::States::USDF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
        } else if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1440;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 1416;
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1416;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 1392;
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
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                    DAT_GameState.setLastEncounteredTroopUnit(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID);
                }
            }
            // The original reads the unit's workplace again here instead of reusing workplace.
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .workerLossCountdown = OpenSHC::Map::Units::WPWL_COUNTDOWN_TICKS;
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.dairyFarmer
                = OpenSHC::Map::Units::States::USDF_WAITING_AT_DAIRY;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
