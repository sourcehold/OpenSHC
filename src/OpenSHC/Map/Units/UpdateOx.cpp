#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Ox.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053FD60
    // FUNCTION: STRONGHOLDCRUSADER 0x0053F940
    void Units::UpdateOx()
    {
        int const unitID = DAT_CurrentUnitSlotID;
        int const workplace = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        if (workplace == 0
            || DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID
                != DAT_BuildingsState.buildings[workplace].uid) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            DAT_UnitsState.units[unitID].movementSpeed = 1;
        }
        DAT_GameState.playerDataArray[owner].nonInteractiveCitizenCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 0;
        short const state = DAT_UnitsState.units[unitID].state.ox;
        if (state == OpenSHC::Map::Units::States::USOX_CHOOSING_NEXT_TASK) {
            DAT_UnitsState.units[unitID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            // both paths write the two stores that send the ox back: written once behind the if, they lose the match
            if (DAT_UnitsState.units[unitID].resourceToDeposit >= OpenSHC::Map::Units::HVW_OX_LOAD) {
                int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                    OpenSHC::Game::Resources::RT_STONE, 1, DAT_UnitsState.units[unitID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) == 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[storage].buildingEntryX,
                        DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox
                        = OpenSHC::Map::Units::States::USOX_CARRYING_STONE_TO_STOCKPILE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker = 80;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox
                    = OpenSHC::Map::Units::States::USOX_GOING_TO_WORKPLACE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox = OpenSHC::Map::Units::States::USOX_GOING_TO_WORKPLACE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USOX_EATING_GRASS) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[unitID].x,
                DAT_UnitsState.units[unitID].y, DAT_BuildingsState.buildings[workplace].x,
                DAT_BuildingsState.buildings[workplace].y);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                DAT_DirectionAlgorithmState.orientation = 4;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .oxEatGrass[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            // a flag, so that the reset is written once: written in each arm, or after both, it loses the match
            BOOLEnum reset = TRUE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                if (DAT_UnitHasBecomeIdle == 0) {
                    reset = FALSE;
                }
            }
            if (reset) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitHasBecomeIdle = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox
                    = OpenSHC::Map::Units::States::USOX_CHOOSING_NEXT_TASK;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit < OpenSHC::Map::Units::HVW_OX_LOAD
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f2 != 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox = OpenSHC::Map::Units::States::USOX_CHOOSING_NEXT_TASK;
            DAT_UnitHasBecomeIdle = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f2 = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USOX_CARRYING_STONE_TO_STOCKPILE) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.units[unitID].movementSpeed = 3;
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                DAT_UnitsState.units[unitID].movementSpeed = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker--;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                DAT_UnitsState.units[unitID].movementSpeed += 5;
                DAT_UnitsState.units[unitID].loopAnimationType = 0;
                return;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox
                    = OpenSHC::Map::Units::States::USOX_UNLOADING_STONE;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USOX_UNLOADING_STONE) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f2 = 0;
            if (DAT_UnitsState.units[unitID].resourceToDeposit <= 0) {
                if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox
                        = OpenSHC::Map::Units::States::USOX_GOING_TO_WORKPLACE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker = 2;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                return;
            }
            if (DAT_BuildingsState.canBuildingStoreTheAmount(
                    DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID, OpenSHC::Game::Resources::RT_STONE, 48)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_STONE, 1,
                    OpenSHC::Map::Units::STRC_STOCKPILE_STONE, 1);
                DAT_GameSynchronyState.finalResults
                    .finalStoneProduced[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_STONE);
                return;
            }
            int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_STONE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            // nested, so that each failed test has its own reset of the load: one test with && loses the match
            if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[storage].buildingEntryX,
                        DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USOX_GOING_TO_WORKPLACE) {
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].loopAnimationType = 16;
            DAT_UnitsState.units[unitID].movementSpeed = 3;
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                DAT_UnitsState.units[unitID].movementSpeed = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                == OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED) {
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_UnitsState.units[unitID].targetX_2,
                        DAT_UnitsState.units[unitID].targetY_2, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_OX_SPECIFIC_COUNTDOWN;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded--;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker--;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                return;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ox = OpenSHC::Map::Units::States::USOX_EATING_GRASS;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .oxDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_OX_DIE);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 332;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 320;
            }
            // loaded oxen use the frames with stone
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber += 12;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        DAT_UnitsState.units[unitID].state.ox = OpenSHC::Map::Units::States::USOX_CHOOSING_NEXT_TASK;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
