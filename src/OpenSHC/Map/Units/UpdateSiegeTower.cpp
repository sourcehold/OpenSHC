#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"
#include "OpenSHC/Globals/TIME_LastSiegeTowerWarningMoment.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode;
    using OpenSHC::Map::MappersEnum;
    using OpenSHC::Map::Units::UnitInstructionType;
    using OpenSHC::Map::Units::UnitLogicState;
    using OpenSHC::Map::Units::UnitType;
    using OpenSHC::Map::Units::States::UnitState;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00544B70
    // FUNCTION: STRONGHOLDCRUSADER 0x00544750
    void Units::UpdateSiegeTower()
    {
        // counted by the AI check only, as in UpdateBatteringRam
        int owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].currentSiegeWeaponCount++;
        int engineersInPlace = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 9;
        OpenSHC::Map::Units::States::UnitState_SiegeTowerShort state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.siegeTower;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 6
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 7) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 99;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 71;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 19;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 71;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.siegeTower
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 4
                ? OpenSHC::Map::Units::States::USTW_WAITING_FOR_CREW
                : OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
        } else if (state == OpenSHC::Map::Units::States::USTW_WAITING_FOR_CREW) {
            // waiting for engineers to man the tower
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 6
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 7) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 99;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 71;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 19;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 71;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner] == -1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 4) {
                // the AI's engineers have been moved away: check whether all are back
                for (int i = 0; i < countof(DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef); ++i) {
                    int engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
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
                    if (max(dx, dy) < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE) {
                        engineersInPlace++;
                    }
                }
                if (engineersInPlace == 4) {
                    for (int i = 0; i < 4; ++i) {
                        int engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                        DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                        DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                        DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 0;
                        DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = 2;
                        DAT_UnitsState.units[engineer].cachedState.engineer
                            = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
                        DAT_UnitsState.units[engineer].updateTickTracker = 0;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
            }
            if (((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks ^ 8)
                    & 15)
                    != 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.siegeTower
                    != OpenSHC::Map::Units::States::USTW_WAITING_FOR_CREW) {
                return;
            }
            // look for four engineers of the same player next to the tower
            int crewCount[9];
            memset(crewCount, 0, sizeof(crewCount));
            int crew[9][4];
            int i;
            for (i = 1; i < (int)DAT_UnitsState.maxUnitCount; ++i) {
                if (DAT_UnitsState.units[i].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (DAT_UnitsState.units[i].unitType != OpenSHC::Map::Units::UT_E_ENGINEER) {
                    continue;
                }
                if (DAT_UnitsState.units[i].targetingType != OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT) {
                    continue;
                }
                if (DAT_UnitsState.units[i].dying != 0) {
                    continue;
                }
                if (DAT_UnitsState.units[i].targetedUnitID__OR__engineerMannedSiegeEngineRef != DAT_CurrentUnitSlotID) {
                    continue;
                }
                if (abs(DAT_UnitsState.units[i].buildingHeight
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                        + DAT_UnitsState.units[i].terrainOrClimbHeight)
                    > 16) {
                    continue;
                }
                int dx = DAT_UnitsState.units[i].microXPosition
                        > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                    ? DAT_UnitsState.units[i].microXPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                    : DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                        - DAT_UnitsState.units[i].microXPosition;
                int dy = DAT_UnitsState.units[i].microYPosition
                        > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                    ? DAT_UnitsState.units[i].microYPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                    : DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                        - DAT_UnitsState.units[i].microYPosition;
                if ((dx > dy ? dx : dy) < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE
                    && crewCount[DAT_UnitsState.units[i].owner] < 4) {
                    crew[DAT_UnitsState.units[i].owner][crewCount[DAT_UnitsState.units[i].owner]] = i;
                    crewCount[DAT_UnitsState.units[i].owner]++;
                }
            }
            int crewOwner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
            if (crewCount[crewOwner] != 4) {
                // the tower is captured by the engineers of another player
                BOOLEnum found = FALSE;
                int newOwner;
                for (newOwner = 1; newOwner < 9; ++newOwner) {
                    if (crewCount[newOwner] == 4) {
                        found = TRUE;
                        break;
                    }
                }
                if (!found) {
                    return;
                }
                DAT_UnitsState.deselectUnit(DAT_CurrentUnitSlotID);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner = (short)newOwner;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = newOwner;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID = (short)newOwner;
                }
                int tribe = DAT_TribesState.createTribe(DAT_UnitsState.units[i].owner, 0);
                DAT_TribesState.addUnitToTribe(tribe, DAT_CurrentUnitSlotID);
                crewOwner = newOwner;
            }
            for (i = 0; i < 4; ++i) {
                int engineer = crew[crewOwner][i];
                DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[engineer].cachedState.engineer
                    = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
                DAT_UnitsState.units[engineer].updateTickTracker = 0;
                DAT_UnitsState.units[engineer].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i] = (short)engineer;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]
                    = DAT_UnitsState.units[engineer].uid;
                DAT_UnitsState.deselectUnit(engineer);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(DAT_UnitsState.units[engineer].owner, engineer, 0);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 4;
        } else if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::USTW_MOVING) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 6
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 7) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 99;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 71;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 19;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 71;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 9;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID) != FALSE) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_WALL) {
                    if (DAT_UnitsState.isAtSecondaryDestination(DAT_CurrentUnitSlotID) != FALSE) {
                        if (DAT_UnitsState.findFreeTileNearby(
                                DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile)
                            == DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget) {
                            // arrived at the wall
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.siegeTower
                                = OpenSHC::Map::Units::States::USTW_DOCKING_AT_WALL;
                            return;
                        }
                    } else if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                                   DAT_UnitsState.units[DAT_CurrentUnitSlotID].requestedDestinationX,
                                   DAT_UnitsState.units[DAT_CurrentUnitSlotID].requestedDestinationY, 0)
                        != FALSE) {
                        return;
                    }
                    int freeTile;
                    int wallTile;
                    if (DAT_PathFindingState.findAccessibleWallAndNearbyFreeTile(DAT_CurrentUnitSlotID,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile, &freeTile, &wallTile)
                        != FALSE) {
                        DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                            freeTile
                                - DAT_ViewportRenderState
                                    .translationMatrix[DAT_ViewportRenderState
                                            .tileTranslationMatrix_YComponent[freeTile]]
                                    .addXgetTile,
                            DAT_ViewportRenderState.tileTranslationMatrix_YComponent[freeTile], 0);
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            = OpenSHC::Map::Units::UIT_ATTACK_WALL;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)wallTile;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = wallTile;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = freeTile;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY
                            = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[wallTile];
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX = (short)wallTile
                            - (short)DAT_ViewportRenderState
                                  .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY]
                                  .addXgetTile;
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                    return;
                }
            } else {
                // keep looking for a better place at the wall
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_WALL
                    && ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks)
                           & 7)
                        == 0
                    && DAT_UnitsState.findFreeTileNearby(
                           DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile)
                        != DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget) {
                    DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                }
                return;
            }
        } else if (state == OpenSHC::Map::Units::States::USTW_DOCKING_AT_WALL) {
            // docking at the wall
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 6
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 7) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 99;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 71;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 19;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 71;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8 + 73;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 0;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented == FALSE) {
                return;
            }
            if (DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY)
                != FALSE) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.siegeTower = OpenSHC::Map::Units::States::USTW_DOCKED;
            // warn the player whose wall is attacked
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID
                && DAT_GameSynchronyState.currentPlayerSlotID
                    == (DAT_TileMapState
                               .WallOwnerLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                           & 7)
                        + 1
                && timeGetTime() - TIME_LastSiegeTowerWarningMoment > 60000) {
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                    || DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                        != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
                    DAT_SFXState.playWAVSFX("General_Warning5.wav");
                }
                TIME_LastSiegeTowerWarningMoment = timeGetTime();
            }
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                != -1) {
                DAT_UnitsState.deselectUnit(DAT_CurrentUnitSlotID);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID, 0);
                int offsetIndex = SEC_RNG.currentNumber2 % 16;
                SEC_RNG.nextRandomNumber2();
                // the engineers leave the tower
                for (int i = 0; i < 4; ++i) {
                    int engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
                    if (DAT_UnitsState.units[engineer].uid
                        != DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]) {
                        continue;
                    }
                    DAT_UnitsState.units[engineer].field_0x3c0 = 0;
                    DAT_UnitsState.units[engineer].targetSearchCooldown = 0;
                    DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                    DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                    DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 32;
                    DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = -2;
                    DAT_UnitsState.units[engineer].cachedState.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    DAT_UnitsState.units[engineer].updateTickTracker = 0;
                    DAT_UnitsState.units[engineer].faceViewer = 1;
                    DAT_UnitsState.units[engineer].totalSizeOfPathPlan = 0;
                    DAT_UnitsState.units[engineer].movementCooldown = 0;
                    int attempts = 0;
                    int tile;
                    int x;
                    int y;
                    do {
                        int tryX = DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[offsetIndex][0]
                            + DAT_UnitsState.units[DAT_CurrentUnitSlotID].x;
                        int tryY = DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[offsetIndex][1]
                            + DAT_UnitsState.units[DAT_CurrentUnitSlotID].y;
                        offsetIndex = (offsetIndex + 1) % 16;
                        DAT_PathFindingState.findWalkableTileThatDoesNotContainUnit(
                            DAT_CurrentUnitSlotID, tryX, tryY, 1);
                        if (DAT_PathFindingState.ALG_ResultTile == 0) {
                            DAT_PathFindingState.findWalkableTileThatDoesNotContainUnit(DAT_CurrentUnitSlotID,
                                DAT_PathFindingState.ALG_ResultX, DAT_PathFindingState.ALG_ResultY, 0);
                            x = DAT_PathFindingState.ALG_ResultX;
                            y = DAT_PathFindingState.ALG_ResultY;
                            tile = DAT_PathFindingState.ALG_ResultTile;
                            if (tile != 0) {
                                break;
                            }
                            attempts++;
                            if (attempts == 16) {
                                // no free tile around the tower: leave the engineer on the tower's own tile
                                tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile;
                                x = DAT_UnitsState.units[DAT_CurrentUnitSlotID].x;
                                y = DAT_UnitsState.units[DAT_CurrentUnitSlotID].y;
                            }
                        } else {
                            tile = DAT_PathFindingState.ALG_ResultTile;
                            y = DAT_PathFindingState.ALG_ResultY;
                            x = DAT_PathFindingState.ALG_ResultX;
                        }
                    } while (tile == 0);
                    DAT_UnitsState.units[engineer].terrainOrClimbHeight = DAT_TileMapState.HeightLayer[tile];
                    DAT_UnitsState.units[engineer].x = (short)x;
                    DAT_UnitsState.units[engineer].mimicCurrentXPosition = (short)x;
                    DAT_UnitsState.units[engineer].tile = tile;
                    DAT_UnitsState.units[engineer].nextTile = tile;
                    DAT_UnitsState.units[engineer].y = (short)y;
                    DAT_UnitsState.units[engineer].mimicCurrentYPosition = (short)y;
                    DAT_UnitsState.units[engineer].microXPosition = (short)(x * 8 + 4);
                    DAT_UnitsState.units[engineer].microYPosition = (short)(y * 8 + 4);
                    DAT_UnitsState.updateMicroPosition(engineer);
                    DAT_UnitsState.resetUnitMovementState(engineer);
                    DAT_UnitsState.units[engineer].animationSheetFrameOffset = 1;
                    DAT_UnitsState.units[engineer].loopAnimationType = 16;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 0;
            } else {
                DAT_TribesState.removeUnitFromTribe(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID);
            }
            DAT_TileMapState.placeBuilding(owner, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x - 1,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y - 1, OpenSHC::Map::M_MAPPER_SIEGE_TOWER_BASE, 3, 15);
            int towerBase = DAT_TileMapState.placedBuildingID;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1 = (short)towerBase;
            DAT_BuildingsState.buildings[towerBase].unitRefID = (short)DAT_CurrentUnitSlotID;
            DAT_BuildingsState.buildings[towerBase].unitRefUID = DAT_UnitsState.units[DAT_CurrentUnitSlotID].uid;
        } else if (state == OpenSHC::Map::Units::States::USTW_DOCKED) {
            // docked
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].renderBatchMode = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 6
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected == 7) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 99;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 81;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = -51;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = 71;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 19;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageYOffset = 71;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 81;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2YOffset_OR_trailImageID = -51;
            }
            DAT_GameState.playerDataArray[owner].countEntities--;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 0;
            DAT_GameState.playerDataArray[owner].armySize--;
            DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                .currentHealth
                = (short)(DAT_BuildingsState
                              .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                              .maxHealth
                    * DAT_UnitsState.units[DAT_CurrentUnitSlotID].health
                    / DAT_UnitsState.units[DAT_CurrentUnitSlotID].maxHealth);
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01
            || state == OpenSHC::Map::Units::States::US_DEATH_03
            || state == OpenSHC::Map::Units::States::US_STONE_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 10000;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 85;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxYOffset = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                // the crew dies with the tower
                for (int i = 0; i < DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                    ++i) {
                    int engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber <= 20) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1 != 0) {
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuildingAndLinkedDuplicates(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1);
            }
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR
            || state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 4) {
                DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1 != 0) {
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuildingAndLinkedDuplicates(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1);
            }
        }
    }

}
}
