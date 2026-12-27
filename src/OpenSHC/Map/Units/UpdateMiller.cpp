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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005550E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00554CC0
    void Units::UpdateMiller()
    {
        int const workplace = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USM_WAITING_FOR_WHEAT;
        // the state is read behind this store: the original finishes the index before it loads the state
        DAT_BuildingsState.buildings[workplace].workers[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
            = (short)DAT_CurrentUnitSlotID;
        OpenSHC::Map::Units::States::UnitState_MillerShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller;
        // one chain whose arms fall out of it: with a block per state that returns, the match is lost
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_GOING_TO_WORKPLACE;
            }
        } else if (state == OpenSHC::Map::Units::States::USM_WAITING_FOR_WHEAT) {
            // idling at the mill
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == -1) {
                DAT_UnitsState.sitDownIfStanding(DAT_CurrentUnitSlotID);
            }
            // the frame stored per arm, and 106 tested though it reads the default's table, as the original does
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .millerStandUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .millerSitDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .millerSitting1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 107) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .millerSitting2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .millerSitting1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 393;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 384;
            }
            int const idle = DAT_UnitHasBecomeIdle;
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, idle, 0) || idle == 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 107) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            int const granary = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                OpenSHC::Game::Resources::RT_WHEAT, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(granary, 1) != 0
                && !DAT_UnitsState.standUpIfSeated(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)granary;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[granary].uid;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[granary].buildingEntryX,
                    DAT_BuildingsState.buildings[granary].buildingEntryY, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_GOING_TO_GET_WHEAT;
            }
        } else if (state == OpenSHC::Map::Units::States::USM_GOING_TO_WORKPLACE) {
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (OpenSHC::Map::Units::UpdateWorker_ConsiderTakingABreak(DAT_CurrentUnitSlotID)) {
                    return;
                }
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_WAITING_FOR_WHEAT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            }
        } else if (state == OpenSHC::Map::Units::States::USM_GOING_TO_GET_WHEAT) {
            // fetching wheat from the granary
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            int const granaryUID = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID;
            int const granary = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID;
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    granary, granaryUID, OpenSHC::Game::Resources::RT_WHEAT)
                <= 0) {
                int const otherGranary = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                    OpenSHC::Game::Resources::RT_WHEAT, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(otherGranary, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)otherGranary;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID
                        = DAT_BuildingsState.buildings[otherGranary].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[otherGranary].buildingEntryX,
                        DAT_BuildingsState.buildings[otherGranary].buildingEntryY, 0);
                    return;
                }
                if (!DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex + 1)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_BuildingsState.addResourceToStockpile(
                granary, granaryUID, OpenSHC::Game::Resources::RT_WHEAT, -1, 32, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                = (short)OpenSHC::Map::Units::ComputeGoodsProduced(
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_MILLER, FALSE);
            if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex + 1)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_RETURNING_WITH_WHEAT;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (state == OpenSHC::Map::Units::States::USM_RETURNING_WITH_WHEAT) {
            // carrying wheat to the mill
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_BuildingsState.buildings[workplace].unitID != 0
                || DAT_BuildingsState.buildings[workplace].extraAnimationState2 != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_WAITING_FOR_FREE_MILL;
                return;
            }
            DAT_BuildingsState.buildings[workplace].unitID = (short)DAT_CurrentUnitSlotID;
            DAT_BuildingsState.buildings[workplace].actionTimer = 300;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller = OpenSHC::Map::Units::States::USM_MILLING_FLOUR;
            DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::USM_MILLING_FLOUR) {
            // grinding inside the mill
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_BuildingsState.buildings[workplace].unitID = (short)DAT_CurrentUnitSlotID;
            if (DAT_BuildingsState.buildings[workplace].extraAnimationState2 == 3) {
                DAT_BuildingsState.buildings[workplace].unitID = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_AWAITING_STORE_SPACE;
                DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::USM_WAITING_FOR_FREE_MILL) {
            // waiting for the mill to be free
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_BuildingsState.buildings[workplace].unitID == 0
                && DAT_BuildingsState.buildings[workplace].extraAnimationState2 == 0) {
                DAT_BuildingsState.buildings[workplace].unitID = (short)DAT_CurrentUnitSlotID;
                DAT_BuildingsState.buildings[workplace].actionTimer = 300;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_MILLING_FLOUR;
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
            }
        } else if (state == OpenSHC::Map::Units::States::USM_AWAITING_STORE_SPACE) {
            // leaving the mill with flour
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber >= 20) {
                DAT_UnitHasBecomeIdle = 1;
            } else if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_FLOUR, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (storage == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::PlayStockpileIsFullWarning();
            }
            if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0
                && DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[storage].buildingEntryX,
                    DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)storage;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_TAKING_GOODS_TO_STORE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                    = (short)OpenSHC::Map::Units::ComputeGoodsProduced(DAT_CurrentUnitSlotID, 0, TRUE);
            }
        } else if (state == OpenSHC::Map::Units::States::USM_TAKING_GOODS_TO_STORE) {
            // carrying flour to the stockpile
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_BuildingsState.canBuildingStoreTheAmount(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    OpenSHC::Game::Resources::RT_FLOUR, 32)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_FLOUR, 1,
                    OpenSHC::Map::Units::STRC_STOCKPILE_FLOUR, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_HOPS);
            } else {
                int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                    OpenSHC::Game::Resources::RT_FLOUR, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)storage;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[storage].buildingEntryX,
                        DAT_BuildingsState.buildings[storage].buildingEntryY, 0);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit > 0) {
                return;
            }
            int const granary = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                OpenSHC::Game::Resources::RT_WHEAT, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(granary, 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)granary;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[granary].uid;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[granary].buildingEntryX,
                    DAT_BuildingsState.buildings[granary].buildingEntryY, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_GOING_TO_GET_WHEAT;
                return;
            }
            if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex + 1)) {
                OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = OpenSHC::Map::Units::States::USM_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            if (OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            }
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 16) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.miller;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0) {
                    DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
                }
                // read again, not `workplace`: the original loads the workplace from the unit here
                DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 2);
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 420;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 396;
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
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 444;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 420;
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
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                    DAT_GameState.setLastEncounteredTroopUnit(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID);
                }
            }
            // read again, not `workplace`: the original loads the workplace from the unit here
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .workerLossCountdown = OpenSHC::Map::Units::WPWL_COUNTDOWN_TICKS;
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.miller
                = OpenSHC::Map::Units::States::USM_WAITING_FOR_WHEAT;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
