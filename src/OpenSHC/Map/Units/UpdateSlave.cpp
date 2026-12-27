#include "../Units.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DWORD_00ee1060.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00572020
    // FUNCTION: STRONGHOLDCRUSADER 0x00571C00
    void Units::UpdateSlave()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].countSlaves2++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_TribesState.addUnitToNewTribe(DAT_CurrentUnitSlotID);
        switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.slave) {
        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_RALLYING;
                if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 12, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].countSlaves++;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT) {
                int const moat
                    = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(owner, DAT_CurrentUnitSlotID, 1);
                // compared with -1 (moat >= 0 loses the match)
                if (moat > -1) {
                    DAT_TileMapState.setXYBasedOnMoatID(moat, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
                    DAT_PathFindingState.climbIsIllegal = 1;
                    if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_TileMapState.ALG_MoatXResult,
                            DAT_TileMapState.ALG_MoatYResult, 0)) {
                        DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            = DAT_TileMapState.ALG_MoatXResult;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                            = DAT_TileMapState.ALG_MoatYResult;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = moat;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_DIG_MOAT;
                        return;
                    }
                    DAT_TileMapState.moats[moat].diggerCrowding -= OpenSHC::Map::MDIG_CROWDING_PER_DIGGER;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                int const moat
                    = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(owner, DAT_CurrentUnitSlotID, 2);
                if (moat > -1) {
                    DAT_TileMapState.setXYBasedOnMoatID(moat, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                        = DAT_TileMapState.ALG_MoatXResult;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine = DAT_TileMapState.ALG_MoatYResult;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = moat;
                    if (DAT_TileMapState.setXYBasedOnMoatID(moat, 2, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                        == 0) {
                        // this order: the original computes the unit pointer before the countdown, stores after it
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                        DAT_TileMapState.moats[moat].diggerCrowding -= OpenSHC::Map::MDIG_CROWDING_PER_DIGGER;
                    } else {
                        if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                                DAT_TileMapState.ALG_MoatXResult, DAT_TileMapState.ALG_MoatYResult, 0)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_FILL_MOAT;
                            return;
                        }
                        DAT_TileMapState.moats[moat].diggerCrowding -= OpenSHC::Map::MDIG_CROWDING_PER_DIGGER;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                    }
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_NEARBY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.slave
                    = OpenSHC::Map::Units::States::USSV_IDLING_RELAXED;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_CLOSE) {
                // the original branches on CEDI_NEARBY only: this arm is UpdateEngineer's shape and stores what the
                // else arm stores (a two-way if / else, or an early return for the first arm, loses the match)
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.slave
                    = OpenSHC::Map::Units::States::USSV_IDLING_ALERT;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.slave
                    = OpenSHC::Map::Units::States::USSV_IDLING_ALERT;
            }
            return;
        case OpenSHC::Map::Units::States::US_RALLYING:
            // gathering at the keep
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = OpenSHC::Map::Enums::CD_SOUTH;
                if ((int)(DAT_GameCore.mapTimeInTicks + DAT_CurrentUnitSlotID)
                            % OpenSHC::Map::Units::UICI_TICKS_BETWEEN_CHECKS
                        == 0
                    && DAT_BuildingsState.getKeepLocationForAIUnit(owner, 12, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
            }
            DAT_GameState.playerDataArray[owner].countSlaves++;
            break;
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].rallyMode != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isMatchingSpeed) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].tribeBehaviorType
                == OpenSHC::Map::Units::STBT_0x400) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            if (DAT_UnitsState.handleUnitMovementWhenTargetingBuildings(DAT_CurrentUnitSlotID) <= 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType == 1015) {
                // arrived at a moat to fill
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget = DAT_TileMapState.returnOwnedMoatAtTile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_FILL_MOAT;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                        = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                              [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile];
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile
                        - DAT_ViewportRenderState
                              .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                      .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine]
                              .addXgetTile;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL;
            return;
        case OpenSHC::Map::Units::States::US_APPEAR: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            // both arms store the sheet offset and the speed: stored once, the match is lost
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            // arrived at the map edge: jump to the actual appear tile
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                 .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID;
            DAT_UnitsState.setPositionOfUnit(DAT_CurrentUnitSlotID,
                tile
                    - DAT_ViewportRenderState
                        .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                        .addXgetTile,
                DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile], DAT_TileMapState.HeightLayer[tile]);
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].plannedDestinationX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].plannedDestinationY, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].fadeType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].fadeCounter = 0;
            break;
        }
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL: {
            // setting a building on fire
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .slaveMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 18)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_SLAVE_FIRE);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 129;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 6) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_FIRE_POP);
            }
            int const building
                = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile];
            if (building == 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            if (building == 0 || DAT_BuildingsState.buildings[building].fireDuration != 0) {
                // nothing left to set on fire
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner]
                    != -1) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                } else if (!DAT_TribesState.moveUnitToBehaviorTarget(
                               DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
            } else if (DAT_BuildingsState.getBuildingFlammabilityFactor(building) == 0) {
                DAT_TileMapState.processDamageToBuildingWithoutUnit(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, 8,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE);
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
                if (DAT_BuildingsState.lightUpBuilding(
                        building, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, 0)) {
                    DAT_AICState.playVictory2BikFromPlayerToPlayer(DAT_BuildingsState.buildings[building].owner, owner);
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            break;
        }
        case OpenSHC::Map::Units::States::US_CLIMBING_LADDER:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
            break;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            break;
        case OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT:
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                    DAT_BuildingsState.prepareCampgroundCoords(owner);
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            break;
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 18)
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_SLAVE_FIRE);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 6) {
                DAT_UnitsState.playHurtSFXForUnit(DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .slaveMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 129;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::USSV_DIGGING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_DIG_MOAT: {
            // digging a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DIG_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                if (!DAT_ViewportRenderState.xyAreValid(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                int const tile = DAT_ViewportRenderState
                                     .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                             .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine]
                                     .addXgetTile
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine);
                if (DAT_DirectionAlgorithmState.orientation != OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection
                        = DAT_DirectionAlgorithmState.orientation;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_MOAT_DIG);
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .digMoat[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 283;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 275
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
                int const occupant = DAT_TileMapState.UnitLayer[tile];
                if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_MOAT) != 0
                    || (occupant != 0 && DAT_UnitsState.units[occupant].someUnitStat4 == 0)) {
                    // the tile is already dug or occupied
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                if (DAT_UnitHasBecomeIdle == 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                // the two closing stores are written on both paths: once behind this block loses the match
                // compared with 1, as the original does (a truth test loses the match)
                if (DAT_TileMapState.advanceMoatDigProgress(DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget)
                    == 1) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
                break;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        }
        case OpenSHC::Map::Units::States::USSV_FILLING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_FILL_MOAT: {
            // filling a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FILL_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            if (!DAT_ViewportRenderState.xyAreValid(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            int const tile = DAT_ViewportRenderState
                                 .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                         .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine]
                                 .addXgetTile
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                      .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine);
            if (DAT_DirectionAlgorithmState.orientation != OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_MOAT_DIG);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .fillMoat[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 283;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 275
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_MOAT) == 0) {
                // the moat is already filled
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
                return;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            int moatOwner = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                // a local of its own: as the index itself, the call loses the match
                int const ownedMoat = DAT_TileMapState.returnOwnedMoatAtTile(tile);
                moatOwner = DAT_TileMapState.moats[ownedMoat].owner;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            // compared with 1, as the original does (a truth test loses the match)
            if (DAT_TileMapState.removeMoat(DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile)
                != 1) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
            if (!DAT_TribesState.moveUnitToBehaviorTarget(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            }
            // warn the player that the enemy fills their moat
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID
                && timeGetTime() - DWORD_00ee1060 > 180000 && moatOwner == DAT_GameSynchronyState.currentPlayerSlotID) {
                // "General_Warning11.wav"
                DAT_SFXState.playWAVSFX(s_General_Warning11_wav_005abe28);
                DWORD_00ee1060 = timeGetTime();
            }
            break;
        }
        case OpenSHC::Map::Units::States::USSV_IDLING_ALERT:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            if ((DAT_CurrentUnitSlotID & 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .slaveIdle5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .slaveIdle6[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 273;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 272;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::USSV_IDLING_RELAXED: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            int const variant = DAT_CurrentUnitSlotID & 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 10;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            if (variant == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .slaveIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (variant == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .slaveIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (variant == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .slaveIdle3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .slaveIdle4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 256;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                DAT_UnitHasBecomeIdle = 1;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            break;
        }
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .slaveDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 423;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 410;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death16[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 439;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 423;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .slaveStoneDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 454;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 439;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            break;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic != 0) {
                return;
            }
            DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
            if (owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_GameState.mapAndTime
                    .hitsDealtToPlayerArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID]++;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                == DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_GameState.mapAndTime.emenyHitArray[owner]++;
            }
            break;
        }
    }

}
}
