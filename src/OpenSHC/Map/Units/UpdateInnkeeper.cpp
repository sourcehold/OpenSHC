#include "../Units.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00540EC0
    void Units::UpdateInnkeeper()
    {
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 3;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        UnitStateShort const state = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown -= 1;
                if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_IDLEUnk) {
            // serving ale
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x5a70[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x5aa4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x5b10[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp.DAT_InnKeeperAnimationIndices
                          [DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 256;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate >= 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            int const storage = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                OpenSHC::Game::Resources::RT_ALE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(storage, 1) == 0) {
                return;
            }
            if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[storage].buildingEntryX,
                    DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STATE_2Unk;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STATE_2Unk) {
            // fetching ale from the stockpile
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .flagonsOfAleOrCheeseOrReleaseDogs
                <= 200) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_ALE)
                <= 0) {
                int const storage = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                    OpenSHC::Game::Resources::RT_ALE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[storage].buildingEntryX,
                        DAT_BuildingsState.buildings[storage].buildingEntryY, 0);
                    return;
                }
                if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 1;
            // The failure follows the then-arm, as in the original (an early return: quick_diff 1.0000 -> 0.9723)
            if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STATE_3Unk;
                if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                    return;
                }
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_ALE, -1, 16, 1);
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STATE_3Unk) {
            // bringing the ale to the inn
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .flagonsOfAleOrCheeseOrReleaseDogs
                <= 150) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_AIM_WEAPONUnk;
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .flagonsOfAleOrCheeseOrReleaseDogs += 160;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            // The full inn follows the then-arm, as in the original (an early return: quick_diff 1.0000 -> 0.9822)
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .flagonsOfAleOrCheeseOrReleaseDogs
                < 400) {
                DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .field_0x28a = 300;
                int const storage = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                    OpenSHC::Game::Resources::RT_ALE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                // The failure follows the then-arm, as in the original (an early return: quick_diff 1.0000 -> 0.9881)
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[storage].buildingEntryX,
                        DAT_BuildingsState.buildings[storage].buildingEntryY, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_STATE_2Unk;
                    return;
                }
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
                return;
            }
            DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_AIM_WEAPONUnk) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].field_0x28a
                = 300;
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .flagonsOfAleOrCheeseOrReleaseDogs
                <= 0) {
                DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .flagonsOfAleOrCheeseOrReleaseDogs
                >= 400) {
                return;
            }
            int const storage = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                OpenSHC::Game::Resources::RT_ALE, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(storage, 1) == 0) {
                return;
            }
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_BuildingsState.buildings[storage].buildingEntryX,
                DAT_BuildingsState.buildings[storage].buildingEntryY, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STATE_2Unk;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown += 1;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .ANIM_Frames_UnitDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 312;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 288;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_03) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .ANIM_Frames_UnitDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 360;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 336;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        }
        if (DAT_UnitsState.checkIfCitizenUnitIsAliveBasedOnState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .ANIM_Frames_UnitDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 336;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 312;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
