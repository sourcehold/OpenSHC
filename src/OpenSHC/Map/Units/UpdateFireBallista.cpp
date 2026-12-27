#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005780E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00577CC0
    void Units::UpdateFireBallista()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        // counted in the waiting state only, but zeroed here, where the original zeroes it
        int present = 0;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].currentSiegeWeaponCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = owner;
        OpenSHC::Map::Units::States::UnitState_FireBallistaShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista;
        if (state == OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET) {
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                    = OpenSHC::Map::Units::States::USFB_WAITING_FOR_CREW;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                    = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
                return;
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                        > OpenSHC::Map::Units::CEDI_SIEGE_ENGINE_ATTACK
                    || !DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                    // no units in range: attack buildings
                    int const building
                        = DAT_BuildingsState.aiFindBuildingToAttack(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::Map::Units::SBSR_FIRE_BALLISTA);
                    if (building != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            = OpenSHC::Map::Units::UIT_ATTACK_BUILDING;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = building;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                            = DAT_BuildingsState.buildings[building].uid;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit = -1;
                    }
                    if (!DAT_UnitsState.harassBuildingsWithSiegeAI(DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                            = -OpenSHC::Map::Units::RTD_FIRE_BALLISTA_NO_TARGET_TICKS;
                        return;
                    }
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                        = OpenSHC::Map::Units::States::USFB_AIMING;
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                    > OpenSHC::Map::Units::CEDI_RANGED_ATTACK
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType != OpenSHC::Map::Units::UIT_ATTACK_LAND
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                    != OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_FIRE_BALLISTA_NO_TARGET_TICKS;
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                        = OpenSHC::Map::Units::States::USFB_AIMING;
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                = -OpenSHC::Map::Units::RTD_FIRE_BALLISTA_NO_TARGET_TICKS;
        } else if (state == OpenSHC::Map::Units::States::USFB_WAITING_FOR_CREW) {
            // waiting for engineers to man the ballista
            // one index for the state's loops: with an index per loop two registers of the crew's stores differ
            int i;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner] == -1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 2) {
                // the AI's engineers have been moved away: check whether both are back
                for (i = 0; i < 2; ++i) {
                    int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                    // three ifs, not one ||: with || the zero for the stores behind the loop is set behind it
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
                    for (i = 0; i < 2; ++i) {
                        int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                        DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                        DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                        DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 0;
                        DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = 2;
                        DAT_UnitsState.units[engineer].cachedState.engineer
                            = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
                        DAT_UnitsState.units[engineer].updateTickTracker = 0;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                        = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
                }
            }
            if (((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks ^ 8)
                    & 15)
                    != 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                    != OpenSHC::Map::Units::States::USFB_WAITING_FOR_CREW) {
                return;
            }
            // look for two engineers of the same player next to the ballista
            int crewCount[9] = { 0 };
            int crew[9][2];
            for (i = 1; i < DAT_UnitsState.maxUnitCount; ++i) {
                if (DAT_UnitsState.units[i].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[i].dying != 0
                    || DAT_UnitsState.units[i].unitType != OpenSHC::Map::Units::UT_E_ENGINEER) {
                    continue;
                }
                if ((DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                            != -1
                        || DAT_UnitsState.units[i].aiUnitBehaviourType != OpenSHC::AI::AIUBT_HARASS_SIEGE)
                    && (DAT_UnitsState.units[i].targetingType != OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT
                        || DAT_UnitsState.units[i].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            != DAT_CurrentUnitSlotID)) {
                    continue;
                }
                if (abs(DAT_UnitsState.units[i].terrainOrClimbHeight
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight
                        + DAT_UnitsState.units[i].buildingHeight)
                    > 16) {
                    continue;
                }
                // dx from the fields, dy through two locals: each gives the original's registers
                int dx;
                if (DAT_UnitsState.units[i].microXPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition) {
                    dx = DAT_UnitsState.units[i].microXPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition;
                } else {
                    dx = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                        - DAT_UnitsState.units[i].microXPosition;
                }
                short const otherY = DAT_UnitsState.units[i].microYPosition;
                short const ownY = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition;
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
                if (distance < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE
                    && crewCount[DAT_UnitsState.units[i].owner] < 2) {
                    crew[DAT_UnitsState.units[i].owner][crewCount[DAT_UnitsState.units[i].owner]] = i;
                    crewCount[DAT_UnitsState.units[i].owner]++;
                }
            }
            int crewOwner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
            if (crewCount[crewOwner] != 2) {
                // the ballista is captured by the engineers of another player
                // the test inside the loop: with it in the header the compiler tests crewOwner twice
                for (crewOwner = 1;; ++crewOwner) {
                    if (crewOwner >= 9) {
                        return;
                    }
                    if (crewCount[crewOwner] == 2) {
                        break;
                    }
                }
                DAT_UnitsState.deselectUnit(DAT_CurrentUnitSlotID);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner = crewOwner;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = crewOwner;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID = crewOwner;
                }
                // fixme: the original passes the owner of units[i], and i is maxUnitCount here, not crewOwner
                int const tribe = DAT_TribesState.createTribe(DAT_UnitsState.units[i].owner, 0);
                // fixme: the original passes the tribe as the unit and the unit as the tribe
                DAT_TribesState.addUnitToTribe(tribe, DAT_CurrentUnitSlotID);
            }
            for (i = 0; i < countof(crew[crewOwner]); ++i) {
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
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                        == -1
                    && DAT_UnitsState.units[engineer].aiUnitBehaviourType == OpenSHC::AI::AIUBT_HARASS_SIEGE) {
                    DAT_TribesState.removeUnitFromTribe(engineer, DAT_UnitsState.units[engineer].tribeID);
                }
                DAT_UnitsState.deselectUnit(engineer);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(DAT_UnitsState.units[engineer].owner, engineer, 0);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 2;
        } else if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::USFB_MOVING) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 22;
            // in both arms: the compiler hoists it between the compare and its jump; one store above the if loses it
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 449;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 449;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown = 0;
        } else if (state == OpenSHC::Map::Units::States::USFB_REPOSITIONING) {
            // moving towards the enemy
            if (DAT_TileMapState.SEC_PathfindingCostTileMap1105[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .siegeTargetPlayerID][DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile]
                <= OpenSHC::Map::Units::SREP_CLOSE_ENOUGH_PATH_COST) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 22;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 449;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].unknownSiegeTentRelated02 != 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                    = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown = 0;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int tile
                    = DAT_PathFindingState.findNearbyTileWithLowestPathCost(OpenSHC::Map::Units::SREP_SEARCH_RADIUS_1,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].siegeTargetPlayerID);
                if (DAT_PathFindingState.bestCostGain <= OpenSHC::Map::Units::SREP_MIN_COST_GAIN) {
                    tile = DAT_PathFindingState.findNearbyTileWithLowestPathCost(
                        OpenSHC::Map::Units::SREP_SEARCH_RADIUS_2, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].siegeTargetPlayerID);
                }
                if (DAT_PathFindingState.bestCostGain <= OpenSHC::Map::Units::SREP_MIN_COST_GAIN) {
                    tile = DAT_PathFindingState.findNearbyTileWithLowestPathCost(
                        OpenSHC::Map::Units::SREP_SEARCH_RADIUS_3, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].siegeTargetPlayerID);
                }
                if (DAT_PathFindingState.bestCostGain <= OpenSHC::Map::Units::SREP_MIN_COST_GAIN) {
                    tile = DAT_PathFindingState.findNearbyTileWithLowestPathCost(
                        OpenSHC::Map::Units::SREP_SEARCH_RADIUS_4, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].siegeTargetPlayerID);
                }
                if (DAT_PathFindingState.bestCostGain <= OpenSHC::Map::Units::SREP_MIN_COST_GAIN) {
                    tile = DAT_PathFindingState.findNearbyTileWithLowestPathCost(
                        OpenSHC::Map::Units::SREP_SEARCH_RADIUS_5, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].siegeTargetPlayerID);
                }
                if (tile > 0) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        tile
                            - DAT_ViewportRenderState
                                .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                                .addXgetTile,
                        DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile], 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackFacingDirection = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            int const current = DAT_CurrentUnitSlotID;
            if (!DAT_UnitsState.hasUnitReachedDestination(current)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown = 0;
            DAT_UnitsState.moveToFreeTileNearby(current);
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::USFB_AIMING) {
            // aiming
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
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
            if (dx * dx + dy * dy > OpenSHC::Map::Units::ARIT_FIRE_BALLISTA * OpenSHC::Map::Units::ARIT_FIRE_BALLISTA) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown
                    = -OpenSHC::Map::Units::RTD_FIRE_BALLISTA_NO_TARGET_TICKS;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                    = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
                return;
            }
            if (DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID, targetX, targetY)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista = OpenSHC::Map::Units::States::USFB_LOADING;
        } else if (state == OpenSHC::Map::Units::States::USFB_LOADING) {
            // loading
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_BALLISTA_LOAD);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .fireBallistaLoad[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                    = OpenSHC::Map::Units::States::USFB_FIRING;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 161
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
        } else if (state == OpenSHC::Map::Units::States::USFB_FIRING) {
            // firing
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .fireBallistaFire[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 - 7
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 161
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 12) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ARAB_BALLISTA_FIRE);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 13
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                int heightOffset = OpenSHC::Map::Units::PAIM_TARGET_POINT_HEIGHT;
                short const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                if (target > 0) {
                    DAT_UnitsState.prepareProjectileTarget(
                        DAT_CurrentUnitSlotID, target, OpenSHC::Map::Units::PAIM_DEFAULT_FLIGHT_TIME);
                } else {
                    DAT_UnitsState.prepareProjectileTarget(
                        DAT_CurrentUnitSlotID, -1, OpenSHC::Map::Units::PAIM_DEFAULT_FLIGHT_TIME);
                    heightOffset = 0;
                }
                DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_FIREBALLISTA,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ + heightOffset);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                    = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.fireBallista
                = OpenSHC::Map::Units::States::USFB_CHOOSING_TARGET;
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01
            || state == OpenSHC::Map::Units::States::US_DEATH_03
            || state == OpenSHC::Map::Units::States::US_STONE_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 10000;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 593;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber <= 200) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR
            || state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic != 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                != 2) {
                return;
            }
            DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
        }
    }

}
}
