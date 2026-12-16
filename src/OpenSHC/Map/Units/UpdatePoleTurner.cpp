#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00557230
    void Units::UpdatePoleTurner()
    {
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::US_IDLEUnk;
        UnitStateShort const state = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk) {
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
                    = OpenSHC::Map::Units::Pathfinding::DNE_UNKNOWN_2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_IDLEUnk) {
            // idling in the workshop
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x58 = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2ac = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x56fc[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 103) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x5748[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 104) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x577c[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x57fc[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 641;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 640;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            int const idle = DAT_UnitHasBecomeIdle;
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, idle, 0)) {
                return;
            }
            if (idle == 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 103;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 103) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 104;
            } else {
                // a ternary: the original picks the substate without a branch
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate != 104 ? 102 : 105;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            // a pike needs two pieces of wood, a spear one
            // a ternary: the original picks the amount without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].poleturner_spearOrPike
                = DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .producedItemType
                    != OpenSHC::Game::Resources::RT_SPEAR
                ? 2
                : 1;
            int const stockpile = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                OpenSHC::Game::Resources::RT_WOOD, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .producedItemTypeNext
                = DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                      .producedItemType;
            if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
            if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                    DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STATE_2Unk;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STATE_2Unk) {
            // taking wood from the stockpile
            OpenSHC::Map::Units::IncrementAndOptionalUpdateAVValueRelated(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_WOOD)
                <= 0) {
                int const stockpile = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                    OpenSHC::Game::Resources::RT_WOOD, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) == 0) {
                    if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_STATE_2Unk;
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 1;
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_WOOD, -1, 48,
                    1);
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STATE_3Unk) {
            // bringing the wood to the workshop
            OpenSHC::Map::Units::IncrementAndOptionalUpdateAVValueRelated(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_BuildingsState.addResourceToStockpile(DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1,
                DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].uid,
                OpenSHC::Game::Resources::RT_WOOD, 1, 48, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .resources[OpenSHC::Game::Resources::RT_WOOD]
                >= DAT_UnitsState.units[DAT_CurrentUnitSlotID].poleturner_spearOrPike) {
                DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .producedItemTypeNext
                    = DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                          .producedItemType;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_JESTER_ROAM_TO;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState
                    = OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk) {
            // walking to the workshop
            OpenSHC::Map::Units::IncrementAndOptionalUpdateAVValueRelated(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (OpenSHC::Map::Units::UpdateWorker_ConsiderTakingABreakUnk(DAT_CurrentUnitSlotID)) {
                    return;
                }
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_AIM_WEAPONUnk) {
            // the pole is finished
            OpenSHC::Map::Units::IncrementAndOptionalUpdateAVValueRelated(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2ac = 1;
            if (DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 1)
                == 0) {
                return;
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_JESTER_ROAM_TO;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState = OpenSHC::Map::Units::States::US_LOOK_AROUNDUnk;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                = (short)OpenSHC::Map::Units::ComputeGoodsProduced(DAT_CurrentUnitSlotID, 1, TRUE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x58 = 1;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk) {
            // turning the pole
            OpenSHC::Map::Units::IncrementAndOptionalUpdateAVValueRelated(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2ac = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 30) {
                DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 3);
                return;
            }
            int const workshop = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    workshop, DAT_BuildingsState.buildings[workshop].uid, OpenSHC::Game::Resources::RT_WOOD)
                > 0) {
                DAT_BuildingsState.buildings[workshop].resources[OpenSHC::Game::Resources::RT_WOOD] = 0;
                DAT_BuildingsState.updateBuildingSignpostCounter(workshop, 2);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_AIM_WEAPONUnk;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_LOOK_AROUNDUnk) {
            // leaving the workshop with the weapon
            // a ternary: the original picks the offset without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset
                = DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .producedItemTypeNext
                    != OpenSHC::Game::Resources::RT_SPEAR
                ? 257
                : 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2ac = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 10) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            int const armory = DAT_BuildingsState.getArmoryWithSpaceLeft(0,
                DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                    .producedItemTypeNext,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit);
            if (armory == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::PlayArmoryIsFullWarning();
            }
            if (DAT_BuildingsState.buildingIsAccessible(armory, 1) == 0) {
                return;
            }
            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[armory].buildingEntryX,
                    DAT_BuildingsState.buildings[armory].buildingEntryY, 0)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)armory;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[armory].uid;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_STAND_UPUnk;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STAND_UPUnk) {
            // carrying the weapon to the armory
            OpenSHC::Map::Units::IncrementAndOptionalUpdateAVValueRelated(DAT_CurrentUnitSlotID, FALSE);
            // a ternary: the original picks the offset without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset
                = DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .producedItemTypeNext
                    != OpenSHC::Game::Resources::RT_SPEAR
                ? 257
                : 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 5) {
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                if (DAT_BuildingsState.getArmoryWithSpaceLeft(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                        DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                            .producedItemTypeNext,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, 1)
                    != 0) {
                    DAT_BuildingsState.addResourceToStockpile(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID,
                        (OpenSHC::Game::Resources::ResourceType)DAT_BuildingsState
                            .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                            .producedItemTypeNext,
                        1, 50, 1);
                    DAT_GameSynchronyState.finalResults
                        .finalWeaponsProduced[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]++;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_WEAPON);
                } else {
                    int const armory = DAT_BuildingsState.getArmoryWithSpaceLeft(0,
                        DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                            .producedItemTypeNext,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit);
                    if (DAT_BuildingsState.buildingIsAccessible(armory, 1) != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)armory;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID
                            = DAT_BuildingsState.buildings[armory].uid;
                        if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                                DAT_BuildingsState.buildings[armory].buildingEntryX,
                                DAT_BuildingsState.buildings[armory].buildingEntryY, 0)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                        }
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                    }
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            OpenSHC::Map::Units::IncrementAndOptionalUpdateAVValueRelated(DAT_CurrentUnitSlotID, TRUE);
            if (OpenSHC::Map::Units::ConsiderHavingABreakNowUnk(
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk)) {
                return;
            }
            // a pike needs two pieces of wood, a spear one
            // a ternary: the original picks the amount without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].poleturner_spearOrPike
                = DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .producedItemType
                    != OpenSHC::Game::Resources::RT_SPEAR
                ? 2
                : 1;
            int const stockpile = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                OpenSHC::Game::Resources::RT_WOOD, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_STATE_2Unk;
                }
                return;
            }
            if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_121) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_JESTER_ROAM_TO) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 16) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0) {
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 2);
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x6d4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 704;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 680;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_03) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x6d4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 680;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 656;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        if (DAT_UnitsState.checkIfCitizenUnitIsAliveBasedOnState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x6d4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 728;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 704;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].idleTimerUnk
                = 4000;
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_IDLEUnk;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
