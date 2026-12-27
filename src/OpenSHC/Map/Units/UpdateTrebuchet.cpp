#include "../Units.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00569830
    // FUNCTION: STRONGHOLDCRUSADER 0x00569410
    void Units::UpdateTrebuchet()
    {
        // one dx and dy for both engineer loops (a pair per loop loses the match)
        int dx;
        int dy;
        int const unitID = DAT_CurrentUnitSlotID;
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].currentSiegeWeaponCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = owner;
        OpenSHC::Map::Units::States::UnitState_TrebuchetShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet;
        // counted by the unmanned state only (declared in its block, it loses the match)
        int engineersInPlace = 0;
        if (state == OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 9;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 289;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                != 3) {
                // not fully manned
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                    = OpenSHC::Map::Units::States::USTB_WAITING_FOR_CREW;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                    = OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET;
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                == -1) {
                if (DAT_UnitsState.harassBuildingsWithSiegeAI(DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                        = OpenSHC::Map::Units::States::USTB_LOADING;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
            } else {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].queuedInstructionType
                        == OpenSHC::Map::Units::UIT_ATTACK_LAND
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].queuedInstructionType
                        == OpenSHC::Map::Units::UIT_THROW_COW) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        = (char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].queuedInstructionType;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].queuedInstructionType = 0;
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
                        == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                        = OpenSHC::Map::Units::States::USTB_AIMING;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::USTB_WAITING_FOR_CREW) {
            // waiting for engineers to man the trebuchet
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 9;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner] == -1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 3) {
                // the AI's engineers have been moved away: check whether all are back
                for (int i = 0; i < 3; ++i) {
                    int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]
                            != DAT_UnitsState.units[engineer].uid
                        || !DAT_UnitsState.hasUnitReachedDestination(engineer)
                        || abs(DAT_UnitsState.units[engineer].terrainOrClimbHeight
                               - DAT_UnitsState.units[unitID].terrainOrClimbHeight
                               - DAT_UnitsState.units[unitID].buildingHeight
                               + DAT_UnitsState.units[engineer].buildingHeight)
                            > 16) {
                        break;
                    }
                    short const ownX = DAT_UnitsState.units[unitID].microXPosition;
                    if (DAT_UnitsState.units[engineer].microXPosition > ownX) {
                        dx = DAT_UnitsState.units[engineer].microXPosition - ownX;
                    } else {
                        dx = ownX - DAT_UnitsState.units[engineer].microXPosition;
                    }
                    short const ownY = DAT_UnitsState.units[unitID].microYPosition;
                    if (DAT_UnitsState.units[engineer].microYPosition > ownY) {
                        dy = DAT_UnitsState.units[engineer].microYPosition - ownY;
                    } else {
                        dy = ownY - DAT_UnitsState.units[engineer].microYPosition;
                    }
                    if (max(dx, dy) < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE) {
                        // state 6 keeps `+= 1` on its three counters (as `++` they move the search's registers)
                        engineersInPlace += 1;
                    }
                }
                if (engineersInPlace == 3) {
                    for (int i = 0; i < 3; ++i) {
                        int const engineer = DAT_UnitsState.units[unitID].manningEngineerRef[i];
                        DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                        DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                        DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 0;
                        DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = 2;
                        DAT_UnitsState.units[engineer].cachedState.engineer
                            = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
                        DAT_UnitsState.units[engineer].updateTickTracker = 0;
                    }
                    DAT_UnitsState.units[unitID].state.trebuchet = OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET;
                }
            }
            if (((DAT_UnitsState.units[unitID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks ^ 8) & 15) != 0) {
                return;
            }
            if (DAT_UnitsState.units[unitID].state.trebuchet != OpenSHC::Map::Units::States::USTB_WAITING_FOR_CREW) {
                return;
            }
            // look for three engineers of the same player next to the trebuchet
            int crewCount[9] = { 0 };
            int crew[9][3];
            // createTribe reads units[searched] after the search
            int searched = 1;
            for (; searched < DAT_UnitsState.maxUnitCount; ++searched) {
                if (DAT_UnitsState.units[searched].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[searched].dying != 0
                    || DAT_UnitsState.units[searched].unitType != OpenSHC::Map::Units::UT_E_ENGINEER
                    || DAT_UnitsState.units[searched].targetingType != OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT
                    || DAT_UnitsState.units[searched].targetedUnitID__OR__engineerMannedSiegeEngineRef != unitID
                    || abs(DAT_UnitsState.units[searched].terrainOrClimbHeight
                           - DAT_UnitsState.units[unitID].terrainOrClimbHeight
                           - DAT_UnitsState.units[unitID].buildingHeight
                           + DAT_UnitsState.units[searched].buildingHeight)
                        > 16) {
                    continue;
                }
                if (DAT_UnitsState.units[searched].microXPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition) {
                    dx = DAT_UnitsState.units[searched].microXPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition;
                } else {
                    dx = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                        - DAT_UnitsState.units[searched].microXPosition;
                }
                if (DAT_UnitsState.units[searched].microYPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition) {
                    dy = DAT_UnitsState.units[searched].microYPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition;
                } else {
                    dy = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                        - DAT_UnitsState.units[searched].microYPosition;
                }
                if (max(dx, dy) < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE
                    && crewCount[DAT_UnitsState.units[searched].owner] < 3) {
                    crew[DAT_UnitsState.units[searched].owner][crewCount[DAT_UnitsState.units[searched].owner]]
                        = searched;
                    crewCount[DAT_UnitsState.units[searched].owner] += 1;
                }
            }
            int crewOwner = DAT_UnitsState.units[unitID].owner;
            if (crewCount[crewOwner] != 3) {
                // the trebuchet is captured by the engineers of another player
                int newOwner = 1;
                // both exit tests in the body, the bound first (in the loop header they lose the match)
                for (;;) {
                    if (newOwner >= 9) {
                        return;
                    }
                    if (crewCount[newOwner] == 3) {
                        break;
                    }
                    newOwner += 1;
                }
                DAT_UnitsState.deselectUnit(DAT_CurrentUnitSlotID);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::UT_NONE);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner = newOwner;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = newOwner;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID = newOwner;
                }
                // fixme: the original passes units[searched].owner with searched = maxUnitCount after the search, not
                // the new owner
                int const tribe = DAT_TribesState.createTribe(DAT_UnitsState.units[searched].owner, 0);
                // fixme: the original passes the tribe as unitID and the trebuchet as tribeID (the parameters
                // are (unitID, tribeID), as main's callers pass them)
                DAT_TribesState.addUnitToTribe(tribe, DAT_CurrentUnitSlotID);
                crewOwner = newOwner;
            }
            for (int i = 0; i < countof(crew[crewOwner]); ++i) {
                int const engineer = crew[crewOwner][i];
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                = OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 3;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USTB_AIMING) {
            // aiming
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 9;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 289;
            if (!DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                return;
            }
            int targetX = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX;
            int targetY = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY;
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
            // the two differences written out: as dx and dy locals they take the targets' registers
            if ((targetX - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x)
                        * (targetX - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x)
                    + (targetY - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                        * (targetY - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                > OpenSHC::Map::Units::ARIT_TREBUCHET * OpenSHC::Map::Units::ARIT_TREBUCHET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_NO_TARGET_TICKS;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                    = OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET;
                return;
            }
            if (DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID, targetX, targetY)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet = OpenSHC::Map::Units::States::USTB_LOADING;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USTB_LOADING) {
            // loading
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_THROW_COW) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_TR_LOAD);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 33) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_TR_FIRE);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .trebuchetLoad[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet = OpenSHC::Map::Units::States::USTB_FIRING;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                + (char)DAT_UnitPropertiesDefinedData.animationFrames
                        .trebuchetLoadOverlay[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                    * 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                + (char)DAT_UnitPropertiesDefinedData.animationFrames
                        .trebuchetLoadOverlay2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                    * 8;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USTB_FIRING) {
            // firing
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_THROW_COW) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .trebuchetFire[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                    + (char)DAT_UnitPropertiesDefinedData.animationFrames
                            .trebuchetFireOverlay[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                        * 8;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                    + (char)DAT_UnitPropertiesDefinedData.animationFrames
                            .trebuchetFireOverlay2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                        * 8;
            }
            if (DAT_UnitPropertiesDefinedData.animationFrames
                        .trebuchetFireOverlay[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                    == 27
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                    != -1) {
                    DAT_UnitsState.prepareProjectileTarget(
                        DAT_CurrentUnitSlotID, -1, OpenSHC::Map::Units::PAIM_DEFAULT_FLIGHT_TIME);
                } else {
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isThrowingCow = 0;
                        if (DAT_AICState.yieldCowThrow(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isThrowingCow = 1;
                        }
                    }
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType != OpenSHC::Map::Units::UIT_THROW_COW
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isThrowingCow == 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stoneAmmunition > 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stoneAmmunition--;
                        DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_TREBUCHET,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ);
                    } else if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.isAIPlayer(owner)) {
                        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionAcquireAmmunitionOrPlanToBuyStone(
                            owner, DAT_CurrentUnitSlotID);
                    }
                } else {
                    // throwing a diseased cow
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isThrowingCow = 1;
                    if (DAT_GameSynchronyState
                            .currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                        != -1) {
                        if (DAT_GameState.playerDataArray[owner].availableCows > 0) {
                            int const cow = DAT_UnitsState.findNearestIdleCowForPlayer(
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
                            if (cow != 0) {
                                DAT_UnitsState.units[cow].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                            }
                            DAT_GameState.playerDataArray[owner].availableCows--;
                        } else {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isThrowingCow = 0;
                        }
                    }
                    // a flag, so that the shot is written once: written in each arm it loses the match
                    BOOLEnum shoot = TRUE;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isThrowingCow == 0) {
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stoneAmmunition > 0) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stoneAmmunition--;
                        } else if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                            && DAT_GameSynchronyState.isAIPlayer(owner)) {
                            OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionAcquireAmmunitionOrPlanToBuyStone(
                                owner, DAT_CurrentUnitSlotID);
                        } else {
                            shoot = FALSE;
                        }
                    }
                    if (shoot) {
                        DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_TREBUCHET,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ);
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isThrowingCow = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].queuedInstructionType
                        = OpenSHC::Map::Units::UIT_NO_TARGET;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                    = OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                = OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 9;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 289;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.trebuchet
                = OpenSHC::Map::Units::States::USTB_CHOOSING_TARGET;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01 || state == OpenSHC::Map::Units::States::US_DEATH_03
            || state == OpenSHC::Map::Units::States::US_STONE_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 10000;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 569;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                // the crew dies with the trebuchet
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber <= 200) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DISAPPEAR
            || state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 32) {
                DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            if (DAT_UnitsState.units[unitID].skipLossStatistic != 0) {
                return;
            }
            if (DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                != 3) {
                return;
            }
            DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
        }
    }

}
}
