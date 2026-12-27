#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Woodcutter.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0054CB30
    // FUNCTION: STRONGHOLDCRUSADER 0x0054C710
    void Units::UpdateWoodcutter()
    {
        // the original reads both here, in front of the state tests
        int const tree = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingTilePosition;
        int const woodcuttersHut = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USWC_RESTING;
        OpenSHC::Map::Units::States::UnitState_WoodcutterShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter;
        if (state == OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 984;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                    = OpenSHC::Map::Units::States::USWC_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber < 10) {
                return;
            }
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1,
                    DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].uid,
                    OpenSHC::Game::Resources::RT_LOGS)
                >= 3) {
                // enough logs to saw planks
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                    = OpenSHC::Map::Units::States::USWC_PREPARING_NEXT_LOG;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                return;
            }
            int const newTree = DAT_LandscapeState.findTree(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
            if (newTree != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingTilePosition = (short)newTree;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID = DAT_LandscapeState.trees[newTree].uid;
                DAT_PathFindingState.findBestAdjacentClimbTileToTarget(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_LandscapeState.trees[newTree].xPosition,
                    DAT_LandscapeState.trees[newTree].yPosition);
                if (DAT_PathFindingState.climbX == DAT_UnitsState.units[DAT_CurrentUnitSlotID].x
                    && DAT_PathFindingState.climbY == DAT_UnitsState.units[DAT_CurrentUnitSlotID].y) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_WALKING_TO_TREE;
                    DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                    return;
                }
                if (DAT_UnitsState.setDestinationForUnit(
                        DAT_CurrentUnitSlotID, DAT_PathFindingState.climbX, DAT_PathFindingState.climbY, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_WALKING_TO_TREE;
                    DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .treePathLength = DAT_UnitsState.units[DAT_CurrentUnitSlotID].totalSizeOfPathPlan;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                    = OpenSHC::Map::Units::States::USWC_RESTING;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter = OpenSHC::Map::Units::States::USWC_RESTING;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_WALKING_TO_TREE) {
            // walking to the tree
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitOrderWhenOnSameTile != 0) {
                    // another woodcutter stands on this tile
                    if (DAT_PathFindingState.findNeighbourTileThatCanServeAsClimbPointClosestToXY(
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_LandscapeState.trees[tree].xPosition,
                            DAT_LandscapeState.trees[tree].yPosition)) {
                        if (DAT_UnitsState.setDestinationForUnit(
                                DAT_CurrentUnitSlotID, DAT_PathFindingState.climbX, DAT_PathFindingState.climbY, 0)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                                = OpenSHC::Map::Units::States::USWC_WALKING_TO_TREE;
                        } else {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                                = OpenSHC::Map::Units::States::USWC_GOING_TO_WORKPLACE;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        }
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                            = OpenSHC::Map::Units::States::USWC_GOING_TO_WORKPLACE;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    }
                } else if (DAT_LandscapeState.isTreeAliveAndMatchingUID(
                               tree, DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_FELLING_TREE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodCutterChopsCount = 0;
                } else if (DAT_LandscapeState.isTreeAdult(
                               tree, DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_CHOPPING_FALLEN_TREE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodCutterChopsCount = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_FELLING_TREE) {
            // felling the tree
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_LandscapeState.trees[tree].xPosition,
                DAT_LandscapeState.trees[tree].yPosition);
            if (DAT_DirectionAlgorithmState.orientation == OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                DAT_DirectionAlgorithmState.orientation = OpenSHC::Map::Enums::CD_SOUTH;
            }
            DAT_DirectionAlgorithmState.orientation += 2;
            if (DAT_DirectionAlgorithmState.orientation >= OpenSHC::Map::Enums::CD_UPPER_LIMIT) {
                DAT_DirectionAlgorithmState.orientation -= OpenSHC::Map::Enums::CD_UPPER_LIMIT;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .woodcutterFellTree[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 12
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_CHOP);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 857;
                if (DAT_LandscapeState.isTreeAliveAndMatchingUID(
                        tree, DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID)) {
                    if (!DAT_LandscapeState.damageTreeAndTriggerDeathIfDepleted(
                            tree, -1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID)) {
                        return;
                    }
                    if (DAT_LandscapeState.trees[tree].stage <= 1) {
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_LILTREE_FALL);
                    } else {
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_TREE_FALL);
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_CHOPPING_FALLEN_TREE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodCutterChopsCount = 0;
                    return;
                }
                if (!DAT_LandscapeState.isTreeAdult(
                        tree, DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                    = OpenSHC::Map::Units::States::USWC_CHOPPING_FALLEN_TREE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodCutterChopsCount = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 761
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_CHOPPING_FALLEN_TREE) {
            // chopping the fallen tree
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_LandscapeState.trees[tree].xPosition,
                DAT_LandscapeState.trees[tree].yPosition);
            if (DAT_DirectionAlgorithmState.orientation == OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                DAT_DirectionAlgorithmState.orientation = OpenSHC::Map::Enums::CD_SOUTH;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodCutterChopsCount == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterChopTreeFirst[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterChopTree[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 7
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_CHOP);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 945;
                if (!DAT_LandscapeState.isTreeAdult(
                        tree, DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodCutterChopsCount++;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodCutterChopsCount
                    <= OpenSHC::Map::Units::HVW_CHOPS_BEFORE_TREE_FALLS) {
                    return;
                }
                DAT_LandscapeState.advanceTreeDecayState(
                    tree, DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID);
                if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                        = OpenSHC::Map::Units::States::USWC_RETURNING_WITH_LOG;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 857
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_RETURNING_WITH_LOG) {
            // carrying the logs to the hut
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 10;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                    = OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK;
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1,
                    DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].uid,
                    OpenSHC::Game::Resources::RT_LOGS, 1, 3, 1);
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_DROP_LOG);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementRunUpTime != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_SAWING_PLANK) {
            // the planks are sawn
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 1)
                == 0) {
                return;
            }
            DAT_BuildingsState.addResourceToStockpile(DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1,
                DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].uid,
                OpenSHC::Game::Resources::RT_WOOD, 1, 3, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                = OpenSHC::Map::Units::States::USWC_PREPARING_NEXT_LOG;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_PREPARING_NEXT_LOG) {
            // sawing
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                < OpenSHC::Map::Units::WSWT_WOODCUTTER_PLANK) {
                DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 3);
                return;
            }
            int const hut = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            int const hutUID = DAT_BuildingsState.buildings[hut].uid;
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(hut, hutUID, OpenSHC::Game::Resources::RT_LOGS) > 0) {
                DAT_BuildingsState.addResourceToStockpile(hut, hutUID, OpenSHC::Game::Resources::RT_LOGS, -1, 3, 1);
                DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 2);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                    = OpenSHC::Map::Units::States::USWC_SAWING_PLANK;
                return;
            }
            DAT_BuildingsState.addResourceToStockpile(hut, hutUID, OpenSHC::Game::Resources::RT_WOOD, -3, 0, 1);
            DAT_BuildingsState.updateBuildingSignpostCounter(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 0);
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                = OpenSHC::Map::Units::States::USWC_AWAITING_STORE_SPACE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_AWAITING_STORE_SPACE) {
            // leaving the hut with the planks
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 513;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 20) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            int const stockpile = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_WOOD, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (stockpile == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::PlayStockpileIsFullWarning();
            }
            if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) == 0) {
                return;
            }
            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                    DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                = OpenSHC::Map::Units::States::USWC_TAKING_GOODS_TO_STORE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                = (short)OpenSHC::Map::Units::ComputeGoodsProduced(
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_WOODCUTTER, TRUE);
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_TAKING_GOODS_TO_STORE) {
            // carrying the planks to the stockpile
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 513;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementRunUpTime != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 641;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 5) {
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            if (DAT_BuildingsState.canBuildingStoreTheAmount(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    OpenSHC::Game::Resources::RT_WOOD, 48)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_WOOD, 1,
                    OpenSHC::Map::Units::STRC_STOCKPILE_WOOD, 1);
                DAT_GameSynchronyState.finalResults
                    .finalWoodProduced[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_WOOD);
            } else {
                int const stockpile = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                    OpenSHC::Game::Resources::RT_WOOD, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(stockpile, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)stockpile;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[stockpile].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryX,
                        DAT_BuildingsState.buildings[stockpile].buildingEntryY, 0);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit > 0) {
                return;
            }
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
            if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                    = OpenSHC::Map::Units::States::USWC_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_GOING_TO_WORKPLACE) {
            // walking to the hut
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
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
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 10;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = (DAT_GameCore.mapTimeInTicks & 1) + 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter = OpenSHC::Map::Units::States::USWC_RESTING;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWC_RESTING) {
            // idling in the hut
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterIdleInHut1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterIdleInHut2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterIdleInHut3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterIdleInHut4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterIdleInHut5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 5) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterIdleInHut6[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 6) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .woodcutterIdleInHut7[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 984;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 960;
            }
            int const idle = DAT_UnitHasBecomeIdle;
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, idle, 7)) {
                return;
            }
            if (idle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate >= 7) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
                = OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1008;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 984;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1032;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 1008;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .woodcutterMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 865;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 857
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_SWISH);
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_BuildingsState.buildings[woodcuttersHut].lostWorkerPenalty += 10;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                    DAT_GameState.setLastEncounteredTroopUnit(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID);
                }
            }
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .workerLossCountdown = OpenSHC::Map::Units::WPWL_COUNTDOWN_TICKS;
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.woodcutter
            = OpenSHC::Map::Units::States::USWC_CHOOSING_NEXT_TASK;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
