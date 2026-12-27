#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0056FDD0
    // FUNCTION: STRONGHOLDCRUSADER 0x0056F9B0
    void Units::UpdateCageDog()
    {
        int const tribe = DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID;
        int const kennel = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_GameState.mapAndTime.cageDogCount++;
        if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 0
            && DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic != OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
        }
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].huntCooldown != 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].huntCooldown--;
        }
        // the dogs vanish together with their kennel
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].dying == 0
            && DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1].uid
                != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].dying = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        }
        OpenSHC::Map::Units::States::UnitState_CageDogShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cageDog;
        if (state == OpenSHC::Map::Units::States::USCD_LOOKING_FOR_ENEMY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                DAT_CurrentUnitSlotID, DAT_TribesState.tribes[tribe].selectionTargetUnitID);
            if (!DAT_UnitsState.tryAttackUnitID(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.findClosestEnemyByAreaAndRange(OpenSHC::Map::Units::CGDG_ATTACK_RANGE,
                        DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                            .buildingEntryX,
                        DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                            .buildingEntryY,
                        DAT_BuildingsState.buildings[kennel].owner))) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cageDog
                    = OpenSHC::Map::Units::States::USCD_RETURNING_TO_KENNEL;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USCD_WAITING_IN_KENNEL) {
            // waiting in the kennel until enough enemies are close
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                <= DAT_UnitsState.units[DAT_CurrentUnitSlotID].cagedogReleaseCheckMoment * 8 + 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cagedogReleaseCheckMoment * 8;
            DAT_PathFindingState.computeTotalUnitsWithinDistance(DAT_BuildingsState.buildings[kennel].owner, 0, 1,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile, OpenSHC::Map::Units::CGDG_ENEMY_SCAN_RADIUS);
            if (DAT_PathFindingState.ALGO_TotalTroopValue >= OpenSHC::Map::Units::CGDG_RELEASE_TROOP_VALUE
                || DAT_PathFindingState.ALGO_TotalTroopCount > OpenSHC::Map::Units::CGDG_RELEASE_TROOP_COUNT) {
                DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.cageDog
                    = OpenSHC::Map::Units::States::USCD_LOOKING_FOR_ENEMY;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USCD_RETURNING_TO_KENNEL) {
            // returning to the kennel
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET
                && DAT_BuildingsState.buildingIsAccessible(kennel, 1) != 0
                && DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[kennel].buildingEntryX,
                    DAT_BuildingsState.buildings[kennel].buildingEntryY, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.cageDog
                    = OpenSHC::Map::Units::States::USCD_WAITING_IN_KENNEL;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_STOP_WALKING) {
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress >= 8) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cageDog
                    = OpenSHC::Map::Units::States::USCD_LOOKING_FOR_ENEMY;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 20;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 7) + 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3c2 != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .cageDogStandUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .cageDogStandUp2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        += DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3c2 != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 624
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 688
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_TribesState.tribes[tribe].predatorNearby != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 3;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cageDog
                    = OpenSHC::Map::Units::States::USCD_LOOKING_FOR_ENEMY;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_CHASE_PREY) {
            // chasing an enemy
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                short const enemyID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                int const enemy = enemyID;
                if (enemyID != 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                            == DAT_UnitsState.units[enemy].uid
                        && DAT_UnitsState.units[enemy].dying == 0 && DAT_UnitsState.units[enemy].isHidden == 0) {
                        if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_UnitsState.units[enemy].x,
                                DAT_UnitsState.units[enemy].y, 0)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = 0;
                        }
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = 0;
                    }
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].chasedEnemyUnitID = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cageDog
                        = OpenSHC::Map::Units::States::USCD_LOOKING_FOR_ENEMY;
                    return;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].currentIndexInPathPlan <= 4
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].totalSizeOfPathPlan > 8) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 50) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cageDogMelee1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cageDogMelee2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cageDogMelee3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cageDogMelee4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cageDogMelee5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_WOLF_ATTACK);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 377
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 1;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            DAT_TribesState.tribes[tribe].hungerCounter = 0;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown == 31
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic;
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_206) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 632;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3c2 = 1;
            // the animation block is written out in each arm: behind one join the two loads of the facing
            // get the same register and move above the branch, and the match is lost
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cageDogLieDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        += DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 24;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        += DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 8
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cageDogLying[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        += DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 24;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        += DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 8
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cageDog
                = OpenSHC::Map::Units::States::USCD_LOOKING_FOR_ENEMY;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 824;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_CORPSE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 800;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_WOLF_DIE);
            }
            return;
        }
        if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .cageDogDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 832;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_CORPSE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 824;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_WOLF_DIE);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_CORPSE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 50) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cageDog = OpenSHC::Map::Units::States::USCD_LOOKING_FOR_ENEMY;
        DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
    }

}
}
