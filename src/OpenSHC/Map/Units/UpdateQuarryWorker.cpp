#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitState_QuarryWorker.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00551190
    // FUNCTION: STRONGHOLDCRUSADER 0x00550D70
    void Units::UpdateQuarryWorker()
    {
        // the original reads all three here, in front of the state tests
        int const workplace = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        int const ox = DAT_BuildingsState.buildings[workplace].oxTetherRelatedUnitID;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USQW_RESTING;
        OpenSHC::Map::Units::States::UnitState_QuarryWorkerShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                    = OpenSHC::Map::Units::States::USQW_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQW_WAITING_AT_OX_TETHER) {
            // at the quarry: fetching the next stone, or sending the loaded ox off
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber < 20) {
                return;
            }
            if (DAT_BuildingsState.buildings[workplace].resources[OpenSHC::Game::Resources::RT_STONE]
                < OpenSHC::Map::Units::HVW_OX_LOAD) {
                int const pile = DAT_BuildingsState.findQuarryPileThatIsCloseAndHasMostStone(owner,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                    DAT_CurrentUnitSlotID);
                if (DAT_BuildingsState.buildingIsAccessible(pile, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)pile;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[pile].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[pile].buildingEntryX,
                        DAT_BuildingsState.buildings[pile].buildingEntryY, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            int const stockpile = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_STONE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0)) {
                    DAT_UnitsState.tracePathFromLadderExitSetDestination(DAT_CurrentUnitSlotID);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                        = OpenSHC::Map::Units::States::USQW_ESCORTING_OX_TO_STOCKPILE;
                    DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .resources[OpenSHC::Game::Resources::RT_STONE] = 0;
                    DAT_UnitsState.units[ox].resourceToDeposit
                        = (short)OpenSHC::Map::Units::ComputeGoodsProduced(ox, OpenSHC::Map::Units::GPPC_QUARRY, TRUE);
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQW_RESTING) {
            // idling at the quarry
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .quarryWorkerIdle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 24;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            }
            int const idle = DAT_UnitHasBecomeIdle;
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, idle, 7) || idle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate >= 7) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                = OpenSHC::Map::Units::States::USQW_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQW_WAITING_FOR_STONE_AT_QUARRY) {
            // picking up a stone at the pile
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                    .uid
                != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                    = OpenSHC::Map::Units::States::USQW_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber < 20) {
                return;
            }
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_STONE)
                > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                if (DAT_BuildingsState.buildingIsAccessible(workplace, 1) != 0) {
                    DAT_BuildingsState.addResourceToStockpile(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_STONE, -1,
                        48, 1);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)workplace;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[workplace].uid;
                    if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                            DAT_BuildingsState.buildings[workplace].buildingEntryX,
                            DAT_BuildingsState.buildings[workplace].buildingEntryY, 0)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 1;
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x410 > 0) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x410--;
                        }
                    }
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x410 = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                = OpenSHC::Map::Units::States::USQW_WAITING_AT_OX_TETHER;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQW_ESCORTING_OX_TO_STOCKPILE) {
            // walking to the stockpile; the ox carries the stone
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                = OpenSHC::Map::Units::States::USQW_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQW_UNLOADING_OX) {
            // taking a stone off the ox's load
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber < 5) {
                return;
            }
            if (DAT_UnitsState.units[ox].resourceToDeposit < 0) {
                return;
            }
            DAT_UnitsState.units[ox].resourceToDeposit--;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 1;
            int const stockpile = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_STONE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                    DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                    = OpenSHC::Map::Units::States::USQW_CARRYING_STONE_TO_STOCKPILE;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQW_GOING_TO_WORKPLACE) {
            // walking to the quarry
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            // a ternary: the original picks the speed without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].currentIndexInPathPlan >= 8 ? 3 : 1;
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            }
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (OpenSHC::Map::Units::UpdateWorker_ConsiderTakingABreak(DAT_CurrentUnitSlotID)) {
                    return;
                }
                if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                    = OpenSHC::Map::Units::States::USQW_WAITING_AT_OX_TETHER;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
            // walking to the stone pile, or back with a stone
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                    = OpenSHC::Map::Units::States::USQW_WAITING_FOR_STONE_AT_QUARRY;
                return;
            }
            DAT_BuildingsState.buildings[workplace].resources[OpenSHC::Game::Resources::RT_STONE]++;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                = OpenSHC::Map::Units::States::USQW_WAITING_AT_OX_TETHER;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USQW_CARRYING_STONE_TO_STOCKPILE) {
            // carrying the stone to the stockpile
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                    = OpenSHC::Map::Units::States::USQW_UNLOADING_OX;
                return;
            }
            if (DAT_BuildingsState.canBuildingStoreTheAmount(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    OpenSHC::Game::Resources::RT_STONE, 48)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_STONE, 1,
                    OpenSHC::Map::Units::STRC_STOCKPILE_STONE, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_DROP_PLANK);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                    = OpenSHC::Map::Units::States::USQW_ESCORTING_OX_TO_STOCKPILE;
                return;
            }
            int const stockpile = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_STONE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0)) {
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.quarryWorker
                = OpenSHC::Map::Units::States::USQW_ESCORTING_OX_TO_STOCKPILE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .quarryWorkerMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 305;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 297
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .quarryWorkerDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 280;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 256;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .quarryWorkerDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 304;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 280;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (state != OpenSHC::Map::Units::States::US_DISAPPEAR) {
            return;
        }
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
        DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
            .workerLossCountdown = OpenSHC::Map::Units::WPWL_COUNTDOWN_TICKS;
    }

}
}
