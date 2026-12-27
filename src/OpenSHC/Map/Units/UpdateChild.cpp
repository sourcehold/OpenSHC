#include "../Units.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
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
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00547BE0
    // FUNCTION: STRONGHOLDCRUSADER 0x005477C0
    void Units::UpdateChild()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        // one counter for all the loops, as the original keeps one stack slot; state 17 reads it after its search
        int i;
        DAT_GameState.playerDataArray[owner].childCount++;
        DAT_GameState.playerDataArray[owner].nonInteractiveCitizenCount++;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].blockedWaitCountdown > 1) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        // too many children
        if (DAT_GameState.playerDataArray[owner].motherCount + DAT_GameState.playerDataArray[owner].childCount
            > OpenSHC::Map::Units::MACH_MOTHERS_AND_CHILDREN_LIMIT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng % 9;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID == 129
            && DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex == 3) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 4;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].health = OpenSHC::Map::Units::MACH_HEALTH;
        OpenSHC::Map::Units::States::UnitState_ChildShort state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child;
        if (state == OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.child
                    = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child = OpenSHC::Map::Units::States::USCI_STANDING_IDLE;
            if (DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].uid
                    != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID
                || DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .logicalState
                    == 0) {
                // the home is gone
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                return;
            }
            if (DAT_GameState.playerDataArray[owner].popularity / 100
                < OpenSHC::Map::Units::MACH_CHILDREN_GO_HOME_BELOW_POPULARITY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_WALKING_HOME;
                return;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                return;
            }
            switch (SEC_RNG.currentNumber2 % 25) {
            case 3:
            case 4:
            case 5:
            case 6:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                break;
            case 7:
            case 8:
            case 9:
            case 18:
                if (DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 1, 0, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_WANDER_RANDOMLY;
                }
                break;
            case 10:
            case 11:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_LOOKING_FOR_BALL_PARTNER;
                break;
            case 12:
            case 13:
            case 14:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID == 128
                    // a ternary: the original picks the state without a branch
                    ? OpenSHC::Map::Units::States::USCI_LOOKING_FOR_BALL_PARTNER
                    : OpenSHC::Map::Units::States::USCI_LOOKING_FOR_PATACAKE_PARTNER;
                break;
            case 15:
            case 16:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_LOOKING_FOR_PATACAKE_PARTNER;
                break;
            case 17:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_GATHERING_GROUP;
                break;
            case 19:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_CHASING_UNIT;
                break;
            case 20:
            case 21:
            case 22:
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_FOLLOWING_LORD;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = (SEC_RNG.currentNumber2 >> 8) % 20;
                break;
            }
            SEC_RNG.nextRandomNumber2();
        } else if (state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            // climbing around
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
        } else if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
            // playing near the home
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
        } else if (state == OpenSHC::Map::Units::States::USCI_RUNNING_HOME) {
            // running home
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const home = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
                if (home == 0
                    || DAT_BuildingsState.buildings[home].uid
                        != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                } else if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                               DAT_BuildingsState.buildings[home].buildingEntryX,
                               DAT_BuildingsState.buildings[home].buildingEntryY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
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
        } else if (state == OpenSHC::Map::Units::States::USCI_WALKING_HOME) {
            // walking home
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const home = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
                if (home == 0
                    || DAT_BuildingsState.buildings[home].uid
                        != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                } else if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                               DAT_BuildingsState.buildings[home].buildingEntryX,
                               DAT_BuildingsState.buildings[home].buildingEntryY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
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
        } else if (state == OpenSHC::Map::Units::States::USCI_LOOKING_FOR_BALL_PARTNER) {
            // looking for a child to play with
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef = 0;
                for (i = 1; i < DAT_UnitsState.maxUnitCount; ++i) {
                    if (DAT_UnitsState.units[i].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE
                        && DAT_UnitsState.units[i].unitType == OpenSHC::Map::Units::UT_CHILD
                        && DAT_UnitsState.units[i].owner == owner
                        && (DAT_UnitsState.units[i].state.child == OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME
                            || DAT_UnitsState.units[i].state.child
                                == OpenSHC::Map::Units::States::USCI_STANDING_IDLE)) {
                        DAT_UnitsState.units[i].state.child = OpenSHC::Map::Units::States::USCI_WALKING_TO_BALL_PARTNER;
                        DAT_UnitsState.units[i].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)i;
                        DAT_UnitsState.units[i].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)DAT_CurrentUnitSlotID;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = SEC_RNG.currentNumber2 % 5 + 1;
                        DAT_UnitsState.units[i].updateTickTracker
                            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker;
                        break;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    return;
                }
            }
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            int const other
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (DAT_UnitsState.units[other].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(other)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = OpenSHC::Map::Units::States::USCI_PLAYING_BALL_FIRST;
        } else if (state == OpenSHC::Map::Units::States::USCI_WALKING_TO_BALL_PARTNER) {
            // walking to the child that wants to play
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const other
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                for (i = 0; i < 4; ++i) {
                    int const offset = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 3) + i;
                    if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                            DAT_UnitsState.units[other].x
                                + DAT_UnitPropertiesDefinedData.childPlayTileOffsets[offset].x,
                            DAT_UnitsState.units[other].y
                                + DAT_UnitPropertiesDefinedData.childPlayTileOffsets[offset].y,
                            0)) {
                        break;
                    }
                    if (i == 3) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                        DAT_UnitsState.units[other].state.child = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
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
            if (DAT_DirectionAlgorithmState.distanceHigh == 1
                && abs(DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                       - DAT_UnitsState.units[other].terrainOrClimbHeight)
                    < 6) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_PLAYING_BALL_SECOND;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
            DAT_UnitsState.units[other].state.child = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
        } else if (state == OpenSHC::Map::Units::States::USCI_PLAYING_BALL_FIRST) {
            // playing together
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .childPlay1A[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 0
                // a ternary: the original picks the state without a branch
                ? OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME
                : OpenSHC::Map::Units::States::USCI_PLAYING_BALL_SECOND;
        } else if (state == OpenSHC::Map::Units::States::USCI_PLAYING_BALL_SECOND) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .childPlay1B[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 377
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 0
                // a ternary: the original picks the state without a branch
                ? OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME
                : OpenSHC::Map::Units::States::USCI_PLAYING_BALL_FIRST;
        } else if (state == OpenSHC::Map::Units::States::USCI_LOOKING_FOR_PATACAKE_PARTNER) {
            // looking for a child to play with (second game)
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef = 0;
                for (i = 1; i < DAT_UnitsState.maxUnitCount; ++i) {
                    if (DAT_UnitsState.units[i].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE
                        && DAT_UnitsState.units[i].unitType == OpenSHC::Map::Units::UT_CHILD
                        && DAT_UnitsState.units[i].owner == owner
                        && (DAT_UnitsState.units[i].state.child == OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME
                            || DAT_UnitsState.units[i].state.child == OpenSHC::Map::Units::States::USCI_STANDING_IDLE)
                        && (DAT_UnitsState.units[i].spriteID == 129 || (DAT_UnitsState.units[i].fixedRng & 3) == 1)) {
                        DAT_UnitsState.units[i].state.child
                            = OpenSHC::Map::Units::States::USCI_WALKING_TO_PATACAKE_PARTNER;
                        DAT_UnitsState.units[i].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)i;
                        DAT_UnitsState.units[i].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)DAT_CurrentUnitSlotID;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = SEC_RNG.currentNumber2 % 5 + 1;
                        DAT_UnitsState.units[i].updateTickTracker
                            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker;
                        break;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    return;
                }
            }
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            int const other
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (DAT_UnitsState.units[other].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(other)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_FIRST;
        } else if (state == OpenSHC::Map::Units::States::USCI_WALKING_TO_PATACAKE_PARTNER) {
            // walking to the child that wants to play (second game)
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int const other
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                for (i = 0; i < 4; ++i) {
                    int const offset = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 3) + i;
                    if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                            DAT_UnitsState.units[other].x
                                + DAT_UnitPropertiesDefinedData.childPlayTileOffsets[offset + 4].x,
                            DAT_UnitsState.units[other].y
                                + DAT_UnitPropertiesDefinedData.childPlayTileOffsets[offset + 4].y,
                            0)) {
                        break;
                    }
                    if (i == 3) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                        DAT_UnitsState.units[other].state.child = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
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
            if (DAT_DirectionAlgorithmState.distanceHigh == 1
                && abs(DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                       - DAT_UnitsState.units[other].terrainOrClimbHeight)
                    < 6) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_SECOND;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
            DAT_UnitsState.units[other].state.child = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
        } else if (state == OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_FIRST) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .childPlay2A[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 505
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 0
                // a ternary: the original picks the state without a branch
                ? OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME
                : OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_SECOND;
        } else if (state == OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_SECOND) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .childPlay2B[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 505
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 0
                // a ternary: the original picks the state without a branch
                ? OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME
                : OpenSHC::Map::Units::States::USCI_PLAYING_PATACAKE_FIRST;
        } else {
            // declared once for the states below, as the original keeps a single stack slot for it
            short random;
            if (state == OpenSHC::Map::Units::States::USCI_GATHERING_GROUP) {
                // gathering a group of children to lead
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .childIdle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = DAT_UnitPropertiesDefinedData.animationFrames.childIdle[0];
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 640;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 640;
                }
                random = SEC_RNG.currentNumber2;
                int followers = random % 8 + 4;
                BOOLEnum found = FALSE;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                    int const leader = DAT_GameState.playerDataArray[owner].childGroupLeaderID;
                    if (leader != 0
                        && DAT_UnitsState.units[leader].uid
                            == DAT_GameState.playerDataArray[owner].childGroupLeaderUID) {
                        // there is a leader already: follow it
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_FOLLOWING_GROUP_LEADER;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)leader;
                        state = OpenSHC::Map::Units::States::USCI_FOLLOWING_GROUP_LEADER;
                    } else {
                        if (leader != 0) {
                            DAT_GameState.playerDataArray[owner].childGroupLeaderID = 0;
                            DAT_GameState.playerDataArray[owner].childGroupLeaderUID = 0;
                        }
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = 0;
                        for (i = 1; i < DAT_UnitsState.maxUnitCount; ++i) {
                            if (DAT_UnitsState.units[i].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE
                                && DAT_UnitsState.units[i].unitType == OpenSHC::Map::Units::UT_CHILD
                                && DAT_UnitsState.units[i].owner == owner
                                && (DAT_UnitsState.units[i].state.child
                                        == OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME
                                    || DAT_UnitsState.units[i].state.child
                                        == OpenSHC::Map::Units::States::USCI_STANDING_IDLE)) {
                                followers--;
                                DAT_UnitsState.units[i].state.child
                                    = OpenSHC::Map::Units::States::USCI_FOLLOWING_GROUP_LEADER;
                                DAT_UnitsState.units[i].destinationNeeded
                                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                                DAT_UnitsState.units[i].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                    = (short)DAT_CurrentUnitSlotID;
                                found = TRUE;
                                if (followers <= 0) {
                                    break;
                                }
                            }
                        }
                        if (!found) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                                = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                            return;
                        }
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 300;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                        DAT_GameState.playerDataArray[owner].childGroupLeaderID = DAT_CurrentUnitSlotID;
                        DAT_GameState.playerDataArray[owner].childGroupLeaderUID
                            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].uid;
                    }
                }
                if (state == OpenSHC::Map::Units::States::USCI_GATHERING_GROUP) {
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                        if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                                = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                            DAT_GameState.playerDataArray[owner].childGroupLeaderID = 0;
                            DAT_GameState.playerDataArray[owner].childGroupLeaderUID = 0;
                            return;
                        }
                    } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        DAT_GameState.playerDataArray[owner].childGroupLeaderID = 0;
                        DAT_GameState.playerDataArray[owner].childGroupLeaderUID = 0;
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 0) {
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_LEADING_GROUP;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = (random >> 5) % 5 + 3;
                    return;
                }
            }
            if (state == OpenSHC::Map::Units::States::USCI_LEADING_GROUP) {
                // leading the group around
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                    DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 2, 0, 1);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        DAT_GameState.playerDataArray[owner].childGroupLeaderID = 0;
                        DAT_GameState.playerDataArray[owner].childGroupLeaderUID = 0;
                        return;
                    }
                } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_GameState.playerDataArray[owner].childGroupLeaderID = 0;
                    DAT_GameState.playerDataArray[owner].childGroupLeaderUID = 0;
                    return;
                }
                if (!DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID)) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 0
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 20) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    DAT_GameState.playerDataArray[owner].childGroupLeaderID = 0;
                    DAT_GameState.playerDataArray[owner].childGroupLeaderUID = 0;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            } else if (state == OpenSHC::Map::Units::States::USCI_FOLLOWING_GROUP_LEADER) {
                // following the leading child
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
                int const leader
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                if (DAT_UnitsState.units[leader].state.child == OpenSHC::Map::Units::States::USCI_GATHERING_GROUP) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                    random = SEC_RNG.currentNumber2;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[leader].x - 3 + random % 7,
                        DAT_UnitsState.units[leader].y - 3 + (random >> 5) % 7, 0);
                    SEC_RNG.nextRandomNumber2();
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        return;
                    }
                } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
                if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                    return;
                }
                if (DAT_UnitsState.units[leader].state.child != OpenSHC::Map::Units::States::USCI_LEADING_GROUP
                    && DAT_UnitsState.units[leader].state.child != OpenSHC::Map::Units::States::USCI_GATHERING_GROUP) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            } else if (state == OpenSHC::Map::Units::States::USCI_CHASING_UNIT) {
                // running after a selectable unit
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef = 0;
                    for (i = 1; i < DAT_UnitsState.maxUnitCount; ++i) {
                        if (DAT_UnitsState.units[i].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE
                            || DAT_UnitsState.units[i].isSelectable_OR_matchTime == 0
                            || DAT_UnitsState.units[i].owner != owner) {
                            continue;
                        }
                        DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_UnitsState.units[i].x,
                            DAT_UnitsState.units[i].y);
                        if (DAT_DirectionAlgorithmState.distanceHigh <= 20) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = (short)i;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                                = SEC_RNG.currentNumber2 % 50 + 25;
                            break;
                        }
                    }
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        == 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                        return;
                    }
                    DAT_UnitsState.setDestinationForUnit(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[i].x, DAT_UnitsState.units[i].y, 0);
                    DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        return;
                    }
                } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
                if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_STANDING_IDLE;
            } else if (state == OpenSHC::Map::Units::States::USCI_FOLLOWING_LORD) {
                // following the lord
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
                if (DAT_GameState.playerDataArray[owner].lordID == 0
                    || DAT_UnitsState.units[DAT_GameState.playerDataArray[owner].lordID].uid
                        != DAT_GameState.playerDataArray[owner].lordUID) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                    random = SEC_RNG.currentNumber2;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_GameState.playerDataArray[owner].lordID].x - 3 + random % 7,
                        DAT_UnitsState.units[DAT_GameState.playerDataArray[owner].lordID].y - 3 + (random >> 5) % 7, 0);
                    SEC_RNG.nextRandomNumber2();
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        return;
                    }
                } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
                if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            } else if (state == OpenSHC::Map::Units::States::USCI_STANDING_IDLE) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .childIdle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 640;
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    if (DAT_GameState.playerDataArray[owner].sumOfTotalEnemyUnitsCount != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                            = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        return;
                    }
                } else if (DAT_GameState.playerDataArray[owner].isSafeFromEnemyTroops == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                        = OpenSHC::Map::Units::States::USCI_RUNNING_HOME;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
                if (DAT_UnitHasBecomeIdle == 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                if ((SEC_RNG.currentNumber2 & 1) == 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
            } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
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
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                    }
                }
            } else {
                if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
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
                    int const home = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
                    if (home == 0) {
                        return;
                    }
                    if (DAT_BuildingsState.buildings[home].uid
                        != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
                        return;
                    }
                    // the child leaves its home's worker list
                    for (i = 0; i < countof(DAT_BuildingsState.buildings[home].workerID); ++i) {
                        if (DAT_BuildingsState.buildings[home].workerID[i] == DAT_CurrentUnitSlotID) {
                            for (int j = i; j < 3; ++j) {
                                DAT_BuildingsState.buildings[home].workerID[j]
                                    = DAT_BuildingsState.buildings[home].workerID[j + 1];
                                DAT_BuildingsState.buildings[home].workerUID[j]
                                    = DAT_BuildingsState.buildings[home].workerUID[j + 1];
                            }
                            DAT_BuildingsState.buildings[home].currentEmployeeCount--;
                            DAT_BuildingsState.buildings[home].workerID[3] = 0;
                            DAT_BuildingsState.buildings[home].workerUID[3] = 0;
                            return;
                        }
                    }
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.child
                    = OpenSHC::Map::Units::States::USCI_CHOOSING_NEXT_GAME;
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            }
        }
    }

}
}
