#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/HitSoundMaterial.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DWORD_00ee1044.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00545DD0
    // FUNCTION: STRONGHOLDCRUSADER 0x005459B0
    void Units::UpdateBatteringRam()
    {
        // counted by the AI check only (declared there, or behind the owner copies, it loses the match)
        int engineersInPlace = 0;
        int const unitID = DAT_CurrentUnitSlotID;
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].currentSiegeWeaponCount++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        OpenSHC::Map::Units::States::UnitState_BatteringRamShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.batteringRam;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 145;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                != 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.batteringRam
                    = OpenSHC::Map::Units::States::USRM_WAITING_FOR_CREW;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USRM_WAITING_FOR_CREW) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 145;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            // an AI ram starts moving once its four engineers stand next to it
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner] == -1
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 4) {
                // three tests, three statements (as one || chain they lose the match)
                for (int i = 0; i < countof(DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef); ++i) {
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
                    for (int i = 0; i < countof(DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef); ++i) {
                        int const engineer = DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i];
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
            // an unmanned ram is captured by the first player with four engineers next to it
            if (((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks ^ 8)
                    & 15)
                != 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.batteringRam
                != OpenSHC::Map::Units::States::USRM_WAITING_FOR_CREW) {
                return;
            }
            int engineerCounts[9];
            int engineerIDs[9][4];
            memset(engineerCounts, 0, sizeof(engineerCounts));
            // createTribe reads units[searched] after the scan
            int searched = 1;
            // six tests, six statements (as one chain they lose the match)
            for (; searched < DAT_UnitsState.maxUnitCount; ++searched) {
                if (DAT_UnitsState.units[searched].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (DAT_UnitsState.units[searched].dying != 0) {
                    continue;
                }
                if (DAT_UnitsState.units[searched].unitType != OpenSHC::Map::Units::UT_E_ENGINEER) {
                    continue;
                }
                if (DAT_UnitsState.units[searched].targetingType != OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT) {
                    continue;
                }
                if (DAT_UnitsState.units[searched].targetedUnitID__OR__engineerMannedSiegeEngineRef
                    != DAT_CurrentUnitSlotID) {
                    continue;
                }
                if (abs(DAT_UnitsState.units[searched].terrainOrClimbHeight
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight
                        + DAT_UnitsState.units[searched].buildingHeight)
                    > 16) {
                    continue;
                }
                int dx;
                if (DAT_UnitsState.units[searched].microXPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition) {
                    dx = DAT_UnitsState.units[searched].microXPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition;
                } else {
                    dx = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition
                        - DAT_UnitsState.units[searched].microXPosition;
                }
                int dy;
                if (DAT_UnitsState.units[searched].microYPosition
                    > DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition) {
                    dy = DAT_UnitsState.units[searched].microYPosition
                        - DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition;
                } else {
                    dy = DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition
                        - DAT_UnitsState.units[searched].microYPosition;
                }
                if (max(dx, dy) < OpenSHC::Map::Units::SCRW_ENGINEER_DISTANCE
                    && engineerCounts[DAT_UnitsState.units[searched].owner] < 4) {
                    engineerIDs[DAT_UnitsState.units[searched].owner]
                               [engineerCounts[DAT_UnitsState.units[searched].owner]] = searched;
                    engineerCounts[DAT_UnitsState.units[searched].owner]++;
                }
            }
            int crewOwner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
            if (engineerCounts[crewOwner] != 4) {
                BOOLEnum found = FALSE;
                int newOwner = 1;
                for (; newOwner < countof(engineerCounts); ++newOwner) {
                    if (engineerCounts[newOwner] == 4) {
                        found = TRUE;
                        break;
                    }
                }
                if (!found) {
                    return;
                }
                DAT_UnitsState.deselectUnit(DAT_CurrentUnitSlotID);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner,
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::UT_NONE);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner = (short)newOwner;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = newOwner;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID = (short)newOwner;
                }
                // fixme: the original passes units[searched].owner with searched = maxUnitCount after the scan,
                // not the new owner
                int const newTribe = DAT_TribesState.createTribe(DAT_UnitsState.units[searched].owner, 0);
                // fixme: the original passes the tribe as unitID and the ram as tribeID (the parameters are
                // (unitID, tribeID), as main's callers pass them)
                DAT_TribesState.addUnitToTribe(newTribe, DAT_CurrentUnitSlotID);
                crewOwner = newOwner;
            }
            for (int i = 0; i < countof(engineerIDs[crewOwner]); ++i) {
                int const engineer = engineerIDs[crewOwner][i];
                DAT_UnitsState.units[engineer].animationCycleNumber = 0;
                DAT_UnitsState.units[engineer].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[engineer].updateTickTracker = 0;
                DAT_UnitsState.units[engineer].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[engineer].engineerManningSiegeStateRef_checkType = 2;
                DAT_UnitsState.units[engineer].cachedState.engineer
                    = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
                DAT_UnitsState.units[engineer].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerRef[i] = (short)engineer;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].manningEngineerUIDRef[i]
                    = DAT_UnitsState.units[engineer].uid;
                DAT_UnitsState.deselectUnit(engineer);
                DAT_UnitsState.clearOrDeselectUnitFromSelection(
                    DAT_UnitsState.units[engineer].owner, engineer, OpenSHC::Map::Units::UT_NONE);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 4;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::USRM_MOVING) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 20;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 145;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown = 0;
            }
            if (DAT_UnitsState.stopUnitIfNextToTarget(DAT_CurrentUnitSlotID) != 0) {
                // through the copy made at the start (made here, it loses the match): the original keeps the
                // unit's offset in a register across that call
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL;
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            if (!DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 2) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_RAM_SWING);
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .batteringRamRam[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 0
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames.batteringRamRam[0];
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber++;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 10
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                    DAT_UnitHasBecomeIdle = 1;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 9
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 145;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            if (DAT_TileMapState.getBuildingHurtSFXID(DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile)
                != OpenSHC::Map::Enums::HSM_NONE) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_RAM_HIT);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int const building
                = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile];
            int const logic
                = DAT_TileMapState.LogicLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile];
            // "Your gates are under attack" at most every 3 minutes
            if (building != 0 && timeGetTime() - DWORD_00ee1044 > 180000
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID
                && DAT_BuildingsState.buildings[building].owner == DAT_GameSynchronyState.currentPlayerSlotID
                && DAT_BuildingsState.buildings[building].logicalState != 0
                && DAT_BuildingsState.buildings[building].logicalState != OpenSHC::Map::Buildings::BLS_REMOVE
                && DAT_BuildingsState.buildings[building].currentHealth > 0
                && (DAT_BuildingsState.buildings[building].buildingType == OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
                    || DAT_BuildingsState.buildings[building].buildingType == OpenSHC::Map::Buildings::BT_GATEHOUSESMALL
                    || DAT_BuildingsState.buildings[building].buildingType == OpenSHC::Map::Buildings::BT_WOODGATE1)) {
                DAT_SFXState.playWAVSFX(
                    // "General_Warning6.wav"
                    s_General_Warning6_wav_005abe10);
                DWORD_00ee1044 = timeGetTime();
            }
            if (DAT_TileMapState.processDamageToBuildingWithoutUnit(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, OpenSHC::Map::Units::BDBU_BATTERING_RAM,
                    0, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE)
                && ((logic & OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE) == 0
                    || !DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 0))) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
            }
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        }
        if (state == OpenSHC::Map::Units::States::US_DEATH_01 || state == OpenSHC::Map::Units::States::US_DEATH_03
            || state == OpenSHC::Map::Units::States::US_STONE_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 10000;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 209;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].imageID2 = 0;
            // the engineers pushing a destroyed ram die with it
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
            }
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
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    == 4) {
                DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
            }
            return;
        }
    }

}
}
