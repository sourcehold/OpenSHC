#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0056A810
    // FUNCTION: STRONGHOLDCRUSADER 0x0056A3F0
    void Units::UpdateMangonel()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].currentSiegeWeaponCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = owner;
        OpenSHC::Map::Units::States::UnitState_MangonelShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel;
        // used by the unmanned state only (declared in its block, it loses the match)
        int engineersInPlace = 0;
        if (state == OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 241;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                != 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                    = OpenSHC::Map::Units::States::USMG_WAITING_FOR_CREW;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                    = OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET;
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                == -1) {
                // the AI shoots at units in range, or else at the closest enemy building
                if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                            <= OpenSHC::Map::Units::CEDI_SIEGE_ENGINE_ATTACK
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_ATTACK_LAND
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_ATTACK_BUILDING)
                    && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                        = OpenSHC::Map::Units::States::USMG_AIMING;
                    return;
                }
                int const building = DAT_BuildingsState.findClosestEnemyBuildingWithinRadius(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::Map::Units::SBSR_MANGONEL);
                if (building != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = building;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                        = DAT_BuildingsState.buildings[building].uid;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].queuedInstructionType
                        = OpenSHC::Map::Units::UIT_ATTACK_BUILDING;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        = OpenSHC::Map::Units::UIT_ATTACK_BUILDING;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                        = OpenSHC::Map::Units::States::USMG_AIMING;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                    > OpenSHC::Map::Units::CEDI_SIEGE_ENGINE_ATTACK
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType != OpenSHC::Map::Units::UIT_ATTACK_LAND
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                    != OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
                return;
            }
            if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.checkTargetBuildingPossibilityOrState(DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootBeforeStop
                        = OpenSHC::Map::Units::RTD_INVALID_BUILDING_ATTEMPTS;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootBeforeStop > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootBeforeStop--;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootBeforeStop == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                        = -OpenSHC::Map::Units::RTD_INVALID_BUILDING_TICKS;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                        = OpenSHC::Map::Units::States::USMG_AIMING;
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMG_WAITING_FOR_CREW) {
            // unmanned, waiting for engineers
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner] == -1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 2) {
                for (int i = 0; i < 2; ++i) {
                    int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]
                        != DAT_UnitsState.units[engineer].uid) {
                        break;
                    }
                    if (!DAT_UnitsState.hasUnitReachedDestination(engineer)) {
                        break;
                    }
                    if (abs(DAT_UnitsState.units[engineer].terrainOrClimbHeight
                            - DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                            - DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight
                            + DAT_UnitsState.units[engineer].buildingHeight)
                        > 16) {
                        break;
                    }
                    // dx and dy are set in both arms: initialised with one arm's value, they lose the match
                    int dx;
                    if (DAT_UnitsState.units[engineer].microXPosition
                        > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition) {
                        dx = DAT_UnitsState.units[engineer].microXPosition
                            - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition;
                    } else {
                        dx = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                            - DAT_UnitsState.units[engineer].microXPosition;
                    }
                    int dy;
                    if (DAT_UnitsState.units[engineer].microYPosition
                        > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition) {
                        dy = DAT_UnitsState.units[engineer].microYPosition
                            - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition;
                    } else {
                        dy = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                            - DAT_UnitsState.units[engineer].microYPosition;
                    }
                    int distance = dy;
                    if (dx > dy) {
                        distance = dx;
                    }
                    if (distance < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE) {
                        engineersInPlace++;
                    }
                }
                if (engineersInPlace == 2) {
                    for (int i = 0; i < 2; ++i) {
                        int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                        DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                        DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                        DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 0;
                        DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = 2;
                        DAT_UnitsState.units[engineer].cachedState.engineer
                            = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
                        DAT_UnitsState.units[engineer].updateTickTracker = 0;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                        = OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET;
                    return;
                }
            }
            if (((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks ^ 8)
                    & 15)
                != 0) {
                return;
            }
            // man the mangonel with two of the owner's engineers standing next to it
            int engineers[2];
            int found = 0;
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[unitID].dying != 0 || DAT_UnitsState.units[unitID].owner != owner
                    || DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_E_ENGINEER
                    || DAT_UnitsState.units[unitID].targetingType != OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT
                    || DAT_UnitsState.units[unitID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                        != DAT_CurrentUnitSlotID
                    || abs(DAT_UnitsState.units[unitID].terrainOrClimbHeight
                           - DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                           - DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight
                           + DAT_UnitsState.units[unitID].buildingHeight)
                        > 16) {
                    continue;
                }
                int dx;
                if (DAT_UnitsState.units[unitID].microXPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition) {
                    dx = DAT_UnitsState.units[unitID].microXPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition;
                } else {
                    dx = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                        - DAT_UnitsState.units[unitID].microXPosition;
                }
                int dy;
                if (DAT_UnitsState.units[unitID].microYPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition) {
                    dy = DAT_UnitsState.units[unitID].microYPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition;
                } else {
                    dy = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                        - DAT_UnitsState.units[unitID].microYPosition;
                }
                int distance = dy;
                if (dx > dy) {
                    distance = dx;
                }
                if (distance >= OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE) {
                    continue;
                }
                engineers[found] = unitID;
                found++;
                if (found >= 2) {
                    break;
                }
            }
            if (found != 2) {
                return;
            }
            for (int i = 0; i < countof(engineers); ++i) {
                int const engineer = engineers[i];
                DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[engineer].updateTickTracker = 0;
                DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[engineer].cachedState.engineer
                    = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
                DAT_UnitsState.units[engineer].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i] = engineer;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]
                    = DAT_UnitsState.units[engineer].uid;
                DAT_UnitsState.deselectUnit(engineer);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(
                    DAT_UnitsState.units[engineer].owner, engineer, OpenSHC::Map::Units::UT_NONE);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                = OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 2;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMG_WAITING_FOR_TARGET) {
            // waiting for a target
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 9;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown++;
                return;
            }
            if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                        = OpenSHC::Map::Units::States::USMG_WAITING_FOR_CREW;
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                = -OpenSHC::Map::Units::RTD_CREW_WAIT_TICKS;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMG_AIMING) {
            // turning towards the target
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 241;
            if (!DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                return;
            }
            int targetX = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX / 8;
            int targetY = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY / 8;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                && DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .uid
                    == DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID) {
                int const halfSize
                    = (int)DAT_BuildingsState
                          .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                          .widthOrHeight
                    / 2;
                targetX = DAT_BuildingsState
                              .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                              .x
                    + halfSize;
                targetY = DAT_BuildingsState
                              .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                              .y
                    + halfSize;
            }
            int const distanceY = targetY - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y;
            int const distanceX = targetX - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x;
            if (distanceX * distanceX + distanceY * distanceY
                > OpenSHC::Map::Units::ARIT_MANGONEL * OpenSHC::Map::Units::ARIT_MANGONEL) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                    = OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET;
                return;
            }
            if (!DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID, targetX, targetY)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel = OpenSHC::Map::Units::States::USMG_LOADING;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMG_LOADING) {
            // loading
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_MA_LOAD);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .mangonelLoad[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel = OpenSHC::Map::Units::States::USMG_FIRING;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 7
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 7
                + (char)DAT_UnitPropertiesDefinedData.animationFrames
                        .mangonelLoadOverlay[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                    * 8;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMG_FIRING) {
            // firing
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_MA_FIRE);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .mangonelFire[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 7
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 7
                    + (char)DAT_UnitPropertiesDefinedData.animationFrames
                            .mangonelFireOverlay[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                        * 8;
            }
            // a volley of seven stones
            if (DAT_UnitPropertiesDefinedData.animationFrames
                        .mangonelFire[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                    == 22
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                for (int i = 0; i < 7; ++i) {
                    DAT_UnitsState.prepareProjectileTarget(
                        DAT_CurrentUnitSlotID, -1, OpenSHC::Map::Units::PAIM_DEFAULT_FLIGHT_TIME);
                    DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_MANGONEL,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ);
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                    = OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                    = OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01 || state == OpenSHC::Map::Units::States::US_DEATH_03
            || state == OpenSHC::Map::Units::States::US_STONE_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 10000;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 481;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            // the engineers manning a destroyed mangonel die with it
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                for (int i = 0; i < DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                    ++i) {
                    int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                    if (DAT_UnitsState.units[engineer].uid
                        != DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]) {
                        continue;
                    }
                    DAT_UnitsState.units[engineer].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                    if (owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        DAT_GameState.mapAndTime.hitsDealtToPlayerArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .lastEncounteredEnemyPlayerID]++;
                    } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                        == DAT_GameSynchronyState.currentPlayerSlotID) {
                        DAT_GameState.mapAndTime.emenyHitArray[owner]++;
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 200) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                int const building = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile];
                if (building != 0) {
                    DAT_BuildingsState.buildings[building].defensiveTowerEngineType = 0;
                }
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 241;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.mangonel
                = OpenSHC::Map::Units::States::USMG_CHOOSING_TARGET;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR
            || state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                int const building = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile];
                if (building != 0) {
                    DAT_BuildingsState.buildings[building].defensiveTowerEngineType = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 2) {
                DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USMG_REMOVING_WITH_CREW) {
            // disbanded: the engineers leave with it
            for (int i = 0; i < DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                ++i) {
                int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                if (DAT_UnitsState.units[engineer].uid
                    == DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]) {
                    DAT_UnitsState.units[engineer].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        }
    }

}
}
