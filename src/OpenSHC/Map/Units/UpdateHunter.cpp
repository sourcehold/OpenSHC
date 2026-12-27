#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitState_Hunter.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0054FC80
    // FUNCTION: STRONGHOLDCRUSADER 0x0054F860
    void Units::UpdateHunter()
    {
        int const huntersPost = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USH_RESTING;
        OpenSHC::Map::Units::States::UnitState_HunterShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter;
        // one else-if chain whose arms fall out: a return closing each state loses the match
        if (state == OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 657;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
                return;
            }
            if (DAT_BuildingsState.buildings[huntersPost].resources[OpenSHC::Game::Resources::RT_MEAT] != 0) {
                // there is meat to bring to the granary
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_AWAITING_STORE_SPACE;
                DAT_BuildingsState.addResourceToStockpile(huntersPost, DAT_BuildingsState.buildings[huntersPost].uid,
                    OpenSHC::Game::Resources::RT_MEAT, -6, 0, 1);
                return;
            }
            int const deer = DAT_UnitsState.findNearestShootableDeer(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_BuildingsState.buildings[huntersPost].workerID[1]].uid
                != DAT_BuildingsState.buildings[huntersPost].workerUID[1]) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter = OpenSHC::Map::Units::States::USH_RESTING;
                return;
            }
            if (deer != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                    = (short)deer;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    = DAT_UnitsState.units[deer].uid;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].woodcutterTreeUID = DAT_UnitsState.units[deer].uid;
                if (DAT_UnitsState.setDestinationForUnit(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[deer].x, DAT_UnitsState.units[deer].y, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                        = OpenSHC::Map::Units::States::USH_APPROACHING_DEER;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter = OpenSHC::Map::Units::States::USH_RESTING;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_NEARBY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter = OpenSHC::Map::Units::States::USH_RESTING;
                return;
            }
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].gatePassageCountdown == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_AIMING_AT_TARGET;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_WAITING_NEAR_ENEMY;
        } else if (state == OpenSHC::Map::Units::States::USH_APPROACHING_DEER) {
            // chasing the deer
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            int const deer
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (DAT_UnitsState.units[deer].uid
                != DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID) {
                if (DAT_UnitsState.findNearestShootableDeer(DAT_CurrentUnitSlotID) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                        = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            int const distance = DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[deer].x, DAT_UnitsState.units[deer].y);
            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition, DAT_UnitsState.units[deer].microXPosition,
                DAT_UnitsState.units[deer].microYPosition);
            if (DAT_DirectionAlgorithmState.distanceHigh <= 20) {
                if (DAT_UnitsState.findNearestShootableDeer(DAT_CurrentUnitSlotID) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                        = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            if (distance > 30 && DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
                return;
            }
            // slows down to a sneak as he gets closer (a larger movementSpeed is slower)
            if (distance > 40) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                return;
            }
            if (distance > 36) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
                return;
            }
            if (distance > 34) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
                return;
            }
            if (distance > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 4;
                return;
            }
            if (distance > 30) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 6;
                return;
            }
            if (distance > 28) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 8;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 10;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementStatus == 2) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT;
            if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].gatePassageCountdown == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_AIMING_AT_TARGET;
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USH_AIMING_AT_TARGET) {
            // aiming
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 10;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementStatus != 0) {
                return;
            }
            if (DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_SHOOTING_AT_TARGET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
        } else if (state == OpenSHC::Map::Units::States::USH_SHOOTING_AT_TARGET) {
            // shooting
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterShoot[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 769
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 22
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                BOOLEnum arrowFired = FALSE;
                if (target > 0) {
                    int const flightTime = DAT_EntityState.computeLineOfSightDistanceEitherDirection(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                            + OpenSHC::Map::Units::PAIM_SHOOTER_HEIGHT
                            + DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight,
                        DAT_UnitsState.units[target].microXPosition, DAT_UnitsState.units[target].microYPosition,
                        DAT_UnitsState.units[target].terrainOrClimbHeight + OpenSHC::Map::Units::PAIM_TARGET_UNIT_HEIGHT
                            + DAT_UnitsState.units[target].buildingHeight);
                    if (flightTime > 0
                        && DAT_UnitsState.units[target].uid == DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID
                        && DAT_UnitsState.units[target].logicalState == OpenSHC::Map::Units::ULS_NORMAL) {
                        DAT_UnitsState.prepareProjectileTarget(DAT_CurrentUnitSlotID, target, flightTime);
                        DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID,
                            OpenSHC::Map::Entities::ET_ARROW_AND_DEFAULT,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ
                                + OpenSHC::Map::Units::PAIM_TARGET_POINT_HEIGHT);
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ARROW_FIRE);
                        arrowFired = TRUE;
                    }
                }
                if (!arrowFired) {
                    if (DAT_UnitsState.findNearestShootableDeer(DAT_CurrentUnitSlotID) != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                            = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                        = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    return;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            int const deer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
            if (DAT_UnitsState.units[deer].uid
                    == DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                && DAT_UnitsState.units[deer].dying != 0) {
                // the deer is shot: walk to the carcass
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_WALKING_TO_CARCASS;
                DAT_UnitsState.setDestinationForUnit(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[deer].x, DAT_UnitsState.units[deer].y, 0);
                return;
            }
            if (DAT_UnitsState.findNearestShootableDeer(DAT_CurrentUnitSlotID) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            // closing return: this arm falling out like the others loses the match
            return;
        } else if (state == OpenSHC::Map::Units::States::USH_WALKING_TO_CARCASS) {
            // walking to the carcass
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 513;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_RETURNING_WITH_KILL;
            int const deer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
            if (DAT_UnitsState.units[deer].uid
                == DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID) {
                DAT_UnitsState.units[deer].updateTickTracker = 1000;
                return;
            }
            if (DAT_UnitsState.findNearestShootableDeer(DAT_CurrentUnitSlotID) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USH_RETURNING_WITH_KILL) {
            // carrying the carcass to the hunter's post
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.hunter
                = OpenSHC::Map::Units::States::USH_BUTCHERING_CARCASS;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USH_BUTCHERING_CARCASS) {
            // butchering
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_BuildingsState.buildings[huntersPost].workers[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                = (short)DAT_CurrentUnitSlotID;
            if (DAT_BuildingsState.updateBuildingSignpostCounter(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 1)
                == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.hunter
                = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USH_AWAITING_STORE_SPACE) {
            // leaving the hunter's post with the meat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 20) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            int const granary = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_MEAT, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (granary == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::WarnIfPlayersGranaryIsFull();
            }
            if (DAT_BuildingsState.buildingIsAccessible(granary, 1) == 0) {
                return;
            }
            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[granary].buildingEntryX,
                    DAT_BuildingsState.buildings[granary].buildingEntryY, 0)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)granary;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[granary].uid;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_TAKING_GOODS_TO_STORE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                = (short)OpenSHC::Map::Units::ComputeGoodsProduced(
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_HUNTER, TRUE);
        } else if (state == OpenSHC::Map::Units::States::USH_TAKING_GOODS_TO_STORE) {
            // carrying the meat to the granary
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    OpenSHC::Game::Resources::RT_MEAT, OpenSHC::Map::Units::STRC_GRANARY_FOOD)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_MEAT, 1,
                    OpenSHC::Map::Units::STRC_GRANARY_FOOD, 1);
                DAT_GameSynchronyState.finalResults
                    .finalFoodProduced[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_FOOD);
            } else {
                int const granary = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                    OpenSHC::Game::Resources::RT_MEAT, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(granary, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)granary;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[granary].uid;
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[granary].buildingEntryX,
                        DAT_BuildingsState.buildings[granary].buildingEntryY, 0);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit > 0) {
                return;
            }
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
            if (DAT_UnitsState.setWorkplaceBuildingEntryAsTarget(DAT_CurrentUnitSlotID, 1)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                    = OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (state == OpenSHC::Map::Units::States::USH_GOING_TO_WORKPLACE) {
            // walking to the hunter's post
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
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
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = (DAT_GameCore.mapTimeInTicks & 1) + 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
        } else if (state == OpenSHC::Map::Units::States::USH_RESTING) {
            // idling at the hunter's post
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterIdleAtPost1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterIdleAtPost2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterIdleAtPost3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterIdleAtPost4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 657;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 656;
            }
            int const idle = DAT_UnitHasBecomeIdle;
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, idle, 2)) {
                return;
            }
            if (idle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
        } else if (state == OpenSHC::Map::Units::States::USH_WAITING_NEAR_ENEMY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterWaiting1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 656;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 640;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .hunterWaiting2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 704;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 689;
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate >= 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
        } else if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .hunterMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 961
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 728;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 704;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_03) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 752;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 728;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 776;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 752;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.hunter;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0) {
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
                DAT_BuildingsState.setBuildingToAppleFarm(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1);
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1, 2);
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic != 0) {
                return;
            }
            DAT_GameState.setLastEncounteredTroopUnit(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID);
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hunter
                = OpenSHC::Map::Units::States::USH_CHOOSING_NEXT_TASK;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
