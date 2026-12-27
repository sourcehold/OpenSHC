#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0056F0F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0056ECD0
    void Units::UpdateBallista()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        // counted in the waiting state only, but zeroed here, where the original zeroes it
        int present = 0;
        DAT_GameState.playerDataArray[owner].currentSiegeWeaponCount++;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = owner;
        OpenSHC::Map::Units::States::UnitState_BallistaShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista;
        if (state == OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 169;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                != 2) {
                // not fully manned
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                    = OpenSHC::Map::Units::States::USBA_WAITING_FOR_CREW;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                    = OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET;
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                == -1) {
                if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                            = OpenSHC::Map::Units::States::USBA_AIMING;
                    }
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                        = OpenSHC::Map::Units::States::USBA_AIMING;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USBA_WAITING_FOR_CREW) {
            // waiting for engineers to man the ballista
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner] == -1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 2) {
                // the AI's engineers have been moved away: check whether both are back
                for (int i = 0; i < 2; ++i) {
                    int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]
                            != DAT_UnitsState.units[engineer].uid
                        || !DAT_UnitsState.hasUnitReachedDestination(engineer)
                        || abs(DAT_UnitsState.units[engineer].terrainOrClimbHeight
                               - DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                               - DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight
                               + DAT_UnitsState.units[engineer].buildingHeight)
                            > 16) {
                        break;
                    }
                    short const ownX = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition;
                    short const otherX = DAT_UnitsState.units[engineer].microXPosition;
                    int dx;
                    if (otherX > ownX) {
                        dx = otherX - ownX;
                    } else {
                        dx = ownX - otherX;
                    }
                    short const ownY = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition;
                    short const otherY = DAT_UnitsState.units[engineer].microYPosition;
                    int dy;
                    if (otherY > ownY) {
                        dy = otherY - ownY;
                    } else {
                        dy = ownY - otherY;
                    }
                    int distance = dy;
                    if (dx > dy) {
                        distance = dx;
                    }
                    if (distance < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE) {
                        present++;
                    }
                }
                if (present == 2) {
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                        = OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET;
                    return;
                }
            }
            if (((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks ^ 8)
                    & 15)
                != 0) {
                return;
            }
            // look for two engineers that were sent to man this ballista
            int crew[2];
            int count = 0;
            for (int i = 1; i < DAT_UnitsState.maxUnitCount; ++i) {
                if (DAT_UnitsState.units[i].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[i].dying != 0 || DAT_UnitsState.units[i].owner != owner
                    || DAT_UnitsState.units[i].unitType != OpenSHC::Map::Units::UT_E_ENGINEER
                    || DAT_UnitsState.units[i].targetingType != OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT
                    || DAT_UnitsState.units[i].targetedUnitID__OR__engineerMannedSiegeEngineRef != DAT_CurrentUnitSlotID
                    || abs(DAT_UnitsState.units[i].terrainOrClimbHeight
                           - DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight
                           - DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                           + DAT_UnitsState.units[i].buildingHeight)
                        > 16) {
                    continue;
                }
                int dx;
                if (DAT_UnitsState.units[i].microXPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition) {
                    dx = DAT_UnitsState.units[i].microXPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition;
                } else {
                    dx = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                        - DAT_UnitsState.units[i].microXPosition;
                }
                int dy;
                if (DAT_UnitsState.units[i].microYPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition) {
                    dy = DAT_UnitsState.units[i].microYPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition;
                } else {
                    dy = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                        - DAT_UnitsState.units[i].microYPosition;
                }
                int distance = dy;
                if (dx > dy) {
                    distance = dx;
                }
                if (distance < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE) {
                    crew[count] = i;
                    count++;
                    if (count >= 2) {
                        break;
                    }
                }
            }
            if (count != 2) {
                return;
            }
            for (int i = 0; i < countof(crew); ++i) {
                int const engineer = crew[i];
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
                DAT_UnitsState.clearOrDeselectUnitFromSelection(DAT_UnitsState.units[engineer].owner, engineer, 0);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                = OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 2;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USBA_WAITING_FOR_TARGET) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 169;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown++;
                return;
            }
            if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                        = OpenSHC::Map::Units::States::USBA_WAITING_FOR_CREW;
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                = -OpenSHC::Map::Units::RTD_CREW_WAIT_TICKS;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USBA_AIMING) {
            // aiming
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 169;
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
            int const dy = targetY - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y;
            int const dx = targetX - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x;
            if (dx * dx + dy * dy > OpenSHC::Map::Units::ARIT_BALLISTA * OpenSHC::Map::Units::ARIT_BALLISTA) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                    = OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET;
                return;
            }
            if (DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID, targetX, targetY)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista = OpenSHC::Map::Units::States::USBA_LOADING;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USBA_LOADING) {
            // loading
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 2) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_BALLISTA_LOAD);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .ballistaLoad[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista = OpenSHC::Map::Units::States::USBA_FIRING;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                + (char)DAT_UnitPropertiesDefinedData.animationFrames
                        .ballistaLoadOverlay[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                    * 8;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USBA_FIRING) {
            // firing
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 2) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_BALLISTA_FIRE);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .ballistaFire[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                    + (char)DAT_UnitPropertiesDefinedData.animationFrames
                            .ballistaFireOverlay[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                        * 8;
            }
            if (DAT_UnitPropertiesDefinedData.animationFrames
                        .ballistaFire[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                    == 12
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                int heightOffset = OpenSHC::Map::Units::PAIM_BALLISTA_TARGET_POINT_HEIGHT;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit < 0) {
                    heightOffset = 0;
                }
                DAT_UnitsState.prepareProjectileTarget(
                    DAT_CurrentUnitSlotID, -1, OpenSHC::Map::Units::PAIM_DEFAULT_FLIGHT_TIME);
                DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_BALLISTA,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ + heightOffset);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                    = OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                = OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01 || state == OpenSHC::Map::Units::States::US_DEATH_03
            || state == OpenSHC::Map::Units::States::US_STONE_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 337;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                // the crew dies with the ballista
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 900) {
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.ballista
                = OpenSHC::Map::Units::States::USBA_CHOOSING_TARGET;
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
        if (state == OpenSHC::Map::Units::States::USBA_REMOVING_WITH_CREW) {
            // dismantled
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
