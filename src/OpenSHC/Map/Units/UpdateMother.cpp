#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DWORD_00ee1048.hpp"
#include "OpenSHC/Globals/DWORD_00ee104c.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00546FE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00546BC0
    void Units::UpdateMother()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].motherCount++;
        DAT_GameState.playerDataArray[owner].nonInteractiveCitizenCount++;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].blockedWaitCountdown > 1) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        if (DAT_GameState.playerDataArray[owner].childCount + DAT_GameState.playerDataArray[owner].motherCount
            > OpenSHC::Map::Units::MACH_MOTHERS_AND_CHILDREN_LIMIT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng % 9;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].health = OpenSHC::Map::Units::MACH_HEALTH;
        OpenSHC::Map::Units::States::UnitState_MotherShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother;
        if (state == OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.mother
                    = OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_ROCKING_BABY;
            int const house = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            if (DAT_BuildingsState.buildings[house].uid
                    != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID
                || DAT_BuildingsState.buildings[house].logicalState == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                return;
            }
            // frightened mothers run home: enemy units outside skirmish, someCount46 == 0 in skirmish
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                return;
            }
            switch (SEC_RNG.currentNumber2 % 22) {
            case 0:
            case 1:
            case 2:
                if (house != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)house;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                }
                break;
            case 3:
            case 4:
            case 5: {
                int const garden
                    = DAT_BuildingsState.pickARandomBuildingOfType(owner, OpenSHC::Map::Buildings::BT_GARDEN);
                if (garden != 0 && garden != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)garden;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_STROLLING_IN_GARDENS;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = (SEC_RNG.currentNumber2 & 3) + 2;
                }
                break;
            }
            case 6: {
                int const church = DAT_BuildingsState.pickARandomBuildingIDOfTheseThreeTypes(owner,
                    OpenSHC::Map::Buildings::BT_CHAPEL, OpenSHC::Map::Buildings::BT_CHURCH,
                    OpenSHC::Map::Buildings::BT_CATHEDRAL);
                if (church != 0 && church != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)church;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                }
                break;
            }
            case 7: {
                int const entertainment = DAT_BuildingsState.pickARandomBuildingIDOfTheseThreeTypes(owner,
                    OpenSHC::Map::Buildings::BT_MAYPOLE, OpenSHC::Map::Buildings::BT_STOCKS,
                    OpenSHC::Map::Buildings::BT_GALLOWS);
                if (entertainment != 0
                    && entertainment != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)entertainment;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                }
                break;
            }
            case 8:
            case 9:
            case 10:
            case 11:
                if (DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 1, 1, 1)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_WANDER_RANDOMLY;
                }
                break;
            case 12:
            case 13:
            case 14:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                    = OpenSHC::Map::Units::States::USMO_WAITING_FOR_OTHER_MOTHER;
                break;
            }
            SEC_RNG.nextRandomNumber2();
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .buildingEntryX,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .buildingEntryY,
                    0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_ROCKING_BABY;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMO_STROLLING_IN_GARDENS) {
            // strolling from garden to garden
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .buildingEntryX,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .buildingEntryY,
                    0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                    = OpenSHC::Map::Units::States::USMO_ROCKING_BABY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID
                = (short)DAT_BuildingsState.findNextBuildingIDForOwnerAndType(owner, OpenSHC::Map::Buildings::BT_GARDEN,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                    = OpenSHC::Map::Units::States::USMO_ROCKING_BABY;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMO_FLEEING_HOME) {
            // fleeing home
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const house = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
                if (house == 0
                    || DAT_BuildingsState.buildings[house].uid
                        != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                    return;
                }
                if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[house].buildingEntryX,
                        DAT_BuildingsState.buildings[house].buildingEntryY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMO_WAITING_FOR_OTHER_MOTHER) {
            // looking for another mother to chat with
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef = 0;
                for (int otherMother = 1; otherMother < DAT_UnitsState.maxUnitCount; ++otherMother) {
                    if (DAT_UnitsState.units[otherMother].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE
                        && DAT_UnitsState.units[otherMother].unitType == OpenSHC::Map::Units::UT_MOTHER
                        && DAT_UnitsState.units[otherMother].owner == owner
                        && (DAT_UnitsState.units[otherMother].state.mother
                                == OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY
                            || DAT_UnitsState.units[otherMother].state.mother
                                == OpenSHC::Map::Units::States::USMO_ROCKING_BABY)) {
                        DAT_UnitsState.units[otherMother].state.mother
                            = OpenSHC::Map::Units::States::USMO_WALKING_TO_OTHER_MOTHER;
                        DAT_UnitsState.units[otherMother].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)otherMother;
                        DAT_UnitsState.units[otherMother].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)DAT_CurrentUnitSlotID;
                        break;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY;
                    return;
                }
            }
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                return;
            }
            int const other
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (DAT_UnitsState.units[other].destinationNeeded
                    == OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET
                && DAT_UnitsState.hasUnitReachedDestination(other)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_CHATTING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMO_WALKING_TO_OTHER_MOTHER) {
            // walking to the other mother
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState
                        .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                        .x,
                    DAT_UnitsState
                        .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                        .y,
                    0);
                DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            int const other
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_UnitsState.units[other].x,
                DAT_UnitsState.units[other].y);
            if (DAT_DirectionAlgorithmState.distanceHigh <= 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_CHATTING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                = OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY;
            DAT_UnitsState.units[other].state.mother = OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMO_CHATTING) {
            // chatting
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 500) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                    = OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMO_ROCKING_BABY) {
            // rocking the baby
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .motherRockBaby[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 2
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                if ((SEC_RNG.currentNumber2 & 1) != 0 && timeGetTime() - DWORD_00ee104c > 8000) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_BABY);
                    DWORD_00ee104c = timeGetTime();
                }
                SEC_RNG.nextRandomNumber2();
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 256;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                        = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_FRIGHTENED;
                return;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
                    = OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMO_FRIGHTENED) {
            // frightened
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .motherFrightened[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 272;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            if (timeGetTime() - DWORD_00ee1048 > 5000) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_GIRL_SCREAM);
                DWORD_00ee1048 = timeGetTime();
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother = OpenSHC::Map::Units::States::USMO_FLEEING_HOME;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic;
            // the original tests each sign with a branch of its own
            if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
            }
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            int const house = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            if (house != 0
                && DAT_BuildingsState.buildings[house].uid
                    == DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
                DAT_BuildingsState.buildings[house].unitRefID = 0;
            }
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mother
            = OpenSHC::Map::Units::States::USMO_CHOOSING_NEXT_ACTIVITY;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
