#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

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
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00564670
    // FUNCTION: STRONGHOLDCRUSADER 0x00564250
    void Units::UpdateEngineer()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        int const targetBuilding = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID;
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
            && DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1
            && DAT_GameSynchronyState.currentAIArray[owner] != 0
            && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_ENGINEERING) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_TribesState.addUnitToNewTribe(DAT_CurrentUnitSlotID);
        DAT_GameState.playerDataArray[owner].armySize++;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].dying == 0) {
            DAT_GameState.playerDataArray[owner].engineerCount++;
            // both tests, as the original makes them
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_HARASS_SIEGE) {
                DAT_GameState.playerDataArray[owner].harassingSiegeEngineerCount++;
                if (DAT_GameState.playerDataArray[owner].harassingSiegeEngineerCount
                    > OpenSHC::AI::AHSE_MAX_ENGINEERS) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                }
            }
        }
        DAT_GameState.playerDataArray[owner].currentEngineers++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = owner;
        switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer) {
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
                if (DAT_BuildingsState.findFreeEngineerAssemblyTile(owner, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].engineersGuildRallyCount++;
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
                            = (short)DAT_TileMapState.ALG_MoatXResult;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                            = (short)DAT_TileMapState.ALG_MoatYResult;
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
                // compared with -1 (moat >= 0 loses the match)
                if (moat > -1) {
                    DAT_TileMapState.setXYBasedOnMoatID(moat, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                        = (short)DAT_TileMapState.ALG_MoatXResult;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                        = (short)DAT_TileMapState.ALG_MoatYResult;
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
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_HOLDING_OIL_POT;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_NEARBY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_IDLING_RELAXED;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_CLOSE) {
                // the same store as the else arm: the original branches here, a two-way if / else would not
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_IDLING_ALERT;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_IDLING_ALERT;
            }
            if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].tribeBehaviorType
                == OpenSHC::Map::Units::STBT_0x400) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_RALLYING:
            // gathering at the assembly point
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_HARASS_SIEGE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isOilDutyEngineer == 0) {
                DAT_GameState.playerDataArray[owner].idleEngineerCount++;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                if (DAT_BuildingsState.findFreeEngineerAssemblyTile(owner, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
                }
            }
            DAT_GameState.playerDataArray[owner].engineersGuildRallyCount++;
            return;
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_HARASS_SIEGE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isOilDutyEngineer == 0) {
                DAT_GameState.playerDataArray[owner].idleEngineerCount++;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            }
            // carrying oil
            // a ternary: the original computes this without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0 ? 501 : 1;
            // a ternary: the original computes this without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0 ? 2 : 1;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].tribeBehaviorType
                    == OpenSHC::Map::Units::STBT_0x400) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 4;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                }
                if (DAT_UnitsState.handleUnitMovementWhenTargetingBuildings(DAT_CurrentUnitSlotID) > 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType == 1015) {
                        // arrived at a moat to fill
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget
                            = DAT_TileMapState.returnOwnedMoatAtTile(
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
                                = (short)DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile
                                - (short)DAT_ViewportRenderState
                                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                              .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine]
                                      .addXgetTile;
                        } else {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                        }
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL;
                    }
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_THROW_OIL) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress >= 8) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                        = OpenSHC::Map::Units::States::USEN_THROWING_OIL;
                }
            }
            return;
        case OpenSHC::Map::Units::States::US_APPEAR: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            }
            // a ternary: the original computes this without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0 ? 501 : 1;
            // a ternary: the original computes this without a branch
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0 ? 2 : 1;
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
            return;
        }
        case OpenSHC::Map::Units::States::US_CLIMBING_LADDER:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 385;
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        case OpenSHC::Map::Units::States::USEN_DIGGING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_DIG_MOAT: {
            // digging a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DIG_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            int const digX = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                 .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            int const digY
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
            if (!DAT_ViewportRenderState.xyAreValid(digX, digY)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            int const tile = DAT_ViewportRenderState.translationMatrix[digY].addXgetTile + digX;
            // the dig fields again, not digX / digY: the original reads them from the unit for this call
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine);
            if (DAT_DirectionAlgorithmState.orientation != OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection
                    = (short)DAT_DirectionAlgorithmState.orientation;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .digMoat[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            int const unitOnTile = DAT_TileMapState.UnitLayer[tile];
            if ((DAT_TileMapState.LogicLayer[tile] & OpenSHC::Map::LogicHelpers::L_MOAT) != 0
                || (unitOnTile != 0 && DAT_UnitsState.units[unitOnTile].someUnitStat4 == 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_TileMapState.advanceMoatDigProgress(DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget)
                == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            }
            return;
        }
        case OpenSHC::Map::Units::States::USEN_FILLING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_FILL_MOAT: {
            // filling a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FILL_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            int const digX = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                 .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            int const digY
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
            if (!DAT_ViewportRenderState.xyAreValid(digX, digY)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            int const tile = DAT_ViewportRenderState.translationMatrix[digY].addXgetTile + digX;
            // the dig fields again, not digX / digY: the original reads them from the unit for this call
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine);
            if (DAT_DirectionAlgorithmState.orientation != OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection
                    = (short)DAT_DirectionAlgorithmState.orientation;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .fillMoat[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 257;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if ((DAT_TileMapState.LogicLayer[tile] & OpenSHC::Map::LogicHelpers::L_MOAT) == 0) {
                // the moat is gone already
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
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
            return;
        }
        case OpenSHC::Map::Units::States::USEN_IDLING_ALERT:
            // standing idle close to enemies
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_HARASS_SIEGE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isOilDutyEngineer == 0) {
                DAT_GameState.playerDataArray[owner].idleEngineerCount++;
            }
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            if ((DAT_CurrentUnitSlotID & 1) != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .engineerStandingIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .engineerStandingIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 377;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 376;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                DAT_UnitHasBecomeIdle = 1;
            }
            // stored, then compared from memory, in two statements as the original
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            if (!DAT_GameSynchronyState.isAIPlayer(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner)) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isOilDutyEngineer != 0) {
                return;
            }
            // the engine can be any siege engine; every siege engine's ..._WAITING_FOR_CREW has the catapult's value
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                    == OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT
                && DAT_UnitsState
                        .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                        .state.catapult
                    == OpenSHC::Map::Units::States::USCP_WAITING_FOR_CREW) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_ENGINEERING
                && DAT_GameState.playerDataArray[owner].aiPlayerState < 5) {
                return;
            }
            if (!DAT_BuildingsState.findFreeEngineerAssemblyTile(owner, DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.setDestinationForUnit(
                DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset, DAT_BuildingsState.DAT_TempYOffset, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_RALLYING;
            DAT_GameState.playerDataArray[owner].engineersGuildRallyCount++;
            return;
        case OpenSHC::Map::Units::States::USEN_IDLING_RELAXED:
            // sitting around
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 10;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_HARASS_SIEGE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isOilDutyEngineer == 0) {
                DAT_GameState.playerDataArray[owner].idleEngineerCount++;
            }
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 501;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == -1) {
                    DAT_UnitsState.sitDownIfStanding(DAT_CurrentUnitSlotID);
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerStandUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 107) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 108) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 109) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 110) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 111) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 112) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting6[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 113) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .engineerSitting7[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 406;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 392;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                    DAT_UnitHasBecomeIdle = 1;
                }
                // no early return: a unit that is not idle goes on to the state's last test
                if (DAT_UnitHasBecomeIdle != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = (DAT_CurrentUnitSlotID & 3) + 106;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                    } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    } else {
                        if ((DAT_GameCore.mapTimeInTicks & 1) != 0) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
                        } else {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate += 2;
                        }
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 113) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                        }
                    }
                    DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
                    if (DAT_GameSynchronyState.isAIPlayer(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner)
                        && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isOilDutyEngineer == 0
                        && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType
                            != OpenSHC::AI::AIUBT_HARASS_SIEGE) {
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT) {
                            int const engine = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                                   .targetedUnitID__OR__engineerMannedSiegeEngineRef;
                            // any siege engine; every siege engine's ..._WAITING_FOR_CREW has the catapult's value
                            if (engine != 0
                                && DAT_UnitsState.units[engine].state.catapult
                                    == OpenSHC::Map::Units::States::USCP_WAITING_FOR_CREW) {
                                return;
                            }
                        }
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType
                                == OpenSHC::AI::AIUBT_ENGINEERING
                            && DAT_GameState.playerDataArray[owner].aiPlayerState < 5) {
                            return;
                        }
                        if (DAT_BuildingsState.findFreeEngineerAssemblyTile(owner, DAT_CurrentUnitSlotID)) {
                            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                                DAT_BuildingsState.DAT_TempXOffset, DAT_BuildingsState.DAT_TempYOffset, 0);
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_RALLYING;
                            DAT_GameState.playerDataArray[owner].engineersGuildRallyCount++;
                        }
                    }
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            }
            return;
        case OpenSHC::Map::Units::States::USEN_RESETTING:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        case OpenSHC::Map::Units::States::USEN_WALKING_TO_SIEGE_TENT: {
            // walking to a siege building to man it
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_HARASS_SIEGE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].aiUnitBehaviourType != OpenSHC::AI::AIUBT_ENGINEERING
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isOilDutyEngineer == 0) {
                DAT_GameState.playerDataArray[owner].idleEngineerCount++;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_BuildingsState.buildings[targetBuilding].uid
                    == DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID
                && DAT_BuildingsState.buildings[targetBuilding].logicalState == OpenSHC::Map::Buildings::BLS_NORMAL) {
                int const employeeCount = DAT_BuildingsState.buildings[targetBuilding].currentEmployeeCount;
                if (employeeCount < (int)DAT_BuildingsState.getRequiredEngineerCountForSiegeBuilding(targetBuilding)
                    && abs(DAT_BuildingsState.buildings[targetBuilding].buildingEntryX
                           - DAT_UnitsState.units[DAT_CurrentUnitSlotID].x)
                        <= 1
                    && abs(DAT_BuildingsState.buildings[targetBuilding].buildingEntryY
                           - DAT_UnitsState.units[DAT_CurrentUnitSlotID].y)
                        <= 1) {
                    // the local indexes this store, the building's own field the next one
                    DAT_BuildingsState.buildings[targetBuilding].workerID[employeeCount] = (short)DAT_CurrentUnitSlotID;
                    DAT_BuildingsState.buildings[targetBuilding]
                        .workerUID[DAT_BuildingsState.buildings[targetBuilding].currentEmployeeCount]
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].uid;
                    DAT_BuildingsState.buildings[targetBuilding].currentEmployeeCount++;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.engineer
                        = OpenSHC::Map::Units::States::USEN_BUILDING_SIEGE_ENGINE;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                    DAT_UnitsState.deselectUnit(DAT_CurrentUnitSlotID);
                    DAT_UnitsState.clearOrDeselectUnitFromSelection(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID, 0);
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        }
        case OpenSHC::Map::Units::States::USEN_BUILDING_SIEGE_ENGINE:
            // inside the siege building
            if (DAT_BuildingsState.buildings[targetBuilding].uid
                == DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic = OpenSHC::Map::Units::States::US_RALLYING;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            return;
        case OpenSHC::Map::Units::States::USEN_WORKING_AT_OIL_SMELTER: {
            // working at the oil pot
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 8;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 501;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            }
            DAT_BuildingsState.buildings[targetBuilding].currentEmployeeCount++;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            if (DAT_BuildingsState.buildings[targetBuilding].uid
                    != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID
                || DAT_BuildingsState.buildings[targetBuilding].logicalState != OpenSHC::Map::Buildings::BLS_NORMAL) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_IDLING_RELAXED;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
                return;
            }
            if (DAT_BuildingsState.isEngineerNotAtAssignedWorkTile(
                    DAT_BuildingsState.buildings[targetBuilding].quarryStockpileID, DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[targetBuilding].currentEmployeeCount)) {
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0)) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_IDLING_RELAXED;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
                return;
            }
            uint activeEngineer = DAT_BuildingsState.getActiveEngineerForBuilding(
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1);
            if (activeEngineer != 0 && activeEngineer != DAT_CurrentUnitSlotID) {
                // waiting for oil
                if (DAT_BuildingsState.buildings[targetBuilding].engineerUnitID <= 0
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit == 0) {
                    DAT_BuildingsState.buildings[targetBuilding].engineerUnitID = (short)DAT_CurrentUnitSlotID;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 4) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isHeatingOil = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .engineerWaitWithOil[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 501;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 677;
                }
            } else {
                // heating the oil
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 8) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                }
                DAT_BuildingsState.buildings[targetBuilding].workerUID[0]
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].uid;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isHeatingOil = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_BuildingsState.buildings[targetBuilding].workerID[0] = (short)DAT_CurrentUnitSlotID;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .engineerHeatOil[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 376;
                } else {
                    if (DAT_BuildingsState.buildings[targetBuilding].uid
                        == DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        if (DAT_BuildingsState.buildings[targetBuilding].resources[OpenSHC::Game::Resources::RT_PITCH]
                            <= 0) {
                            // fetch more pitch
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                                = OpenSHC::Map::Units::States::USEN_FETCHING_PITCH;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        } else if (DAT_BuildingsState.buildings[targetBuilding].engineerUnitID != 0) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.engineer
                                = OpenSHC::Map::Units::States::USEN_FILLING_OIL_POT;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                            DAT_BuildingsState.buildings[targetBuilding].state = 6;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                        } else if (DAT_BuildingsState.buildings[targetBuilding]
                                       .resources[OpenSHC::Game::Resources::RT_PITCH]
                            < 9) {
                            // too little pitch to start
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                                = OpenSHC::Map::Units::States::USEN_FETCHING_PITCH;
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        }
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    }
                }
                DAT_BuildingsState.buildings[targetBuilding].engineerUnitID = 0;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    == OpenSHC::Map::Units::States::USEN_WORKING_AT_OIL_SMELTER
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                    == OpenSHC::Map::Units::UIT_MOVE_TO_THROW_OIL) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            }
            return;
        }
        case OpenSHC::Map::Units::States::USEN_FETCHING_PITCH:
            // fetching pitch from the stockpile
            DAT_BuildingsState.buildings[targetBuilding].currentEmployeeCount++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                int const storage = DAT_BuildingsState.getStorageBuildingForResourceTypeAndAmount(
                    OpenSHC::Game::Resources::RT_PITCH, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingID = (short)storage;
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_BuildingsState.buildings[storage].buildingEntryX,
                        DAT_BuildingsState.buildings[storage].buildingEntryY, 0);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingUID
                        = DAT_BuildingsState.buildings[storage].uid;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                        = OpenSHC::Map::Units::States::USEN_WORKING_AT_OIL_SMELTER;
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_BuildingsState.getBuildingResourceAmountByUid(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingUID, OpenSHC::Game::Resources::RT_PITCH)
                <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_BuildingsState.addResourceToStockpile(DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingUID, OpenSHC::Game::Resources::RT_PITCH, -1,
                48, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                = OpenSHC::Map::Units::States::USEN_CARRYING_PITCH_TO_SMELTER;
            return;
        case OpenSHC::Map::Units::States::USEN_CARRYING_PITCH_TO_SMELTER:
            // bringing the pitch back to the oil pot
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                DAT_BuildingsState.isEngineerNotAtAssignedWorkTile(
                    DAT_BuildingsState.buildings[targetBuilding].quarryStockpileID, DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[targetBuilding].currentEmployeeCount);
                DAT_UnitsState.setDestinationForUnit(
                    DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset, DAT_BuildingsState.DAT_TempYOffset, 0);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 701;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.engineer
                = OpenSHC::Map::Units::States::USEN_TIPPING_PITCH_INTO_SMELTER;
            DAT_BuildingsState.buildings[targetBuilding].state = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        case OpenSHC::Map::Units::States::USEN_TIPPING_PITCH_INTO_SMELTER:
            DAT_BuildingsState.buildings[targetBuilding].workers[0] = (short)DAT_CurrentUnitSlotID;
            if (DAT_BuildingsState.updateBuildingSignpostCounter(targetBuilding, 1) == 0) {
                return;
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(targetBuilding, 3);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.engineer
                = OpenSHC::Map::Units::States::USEN_WORKING_AT_OIL_SMELTER;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        case OpenSHC::Map::Units::States::USEN_FILLING_OIL_POT:
            // the same body as state 14: the original keeps both copies, and one shared arm loses the match
            DAT_BuildingsState.buildings[targetBuilding].workers[0] = (short)DAT_CurrentUnitSlotID;
            if (DAT_BuildingsState.updateBuildingSignpostCounter(targetBuilding, 1) == 0) {
                return;
            }
            DAT_BuildingsState.updateBuildingSignpostCounter(targetBuilding, 3);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.engineer
                = OpenSHC::Map::Units::States::USEN_WORKING_AT_OIL_SMELTER;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        case OpenSHC::Map::Units::States::USEN_HOLDING_OIL_POT:
            // holding oil, waiting for an order
            DAT_TroopValueState.ifNecessaryThrowOilAutomatically(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_THROW_OIL) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_MOVE_TO_THROW_OIL;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_THROWING_OIL;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .engineerWaitWithOil[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 629;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        case OpenSHC::Map::Units::States::USEN_THROWING_OIL:
            // throwing oil
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .engineerThrowOil[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.engineer
                    = OpenSHC::Map::Units::States::USEN_WORKING_AT_OIL_SMELTER;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].x;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].y;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 621
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame != 7
                || !DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX * 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY * 8;
            DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_BOILING_OIL,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ
                    + OpenSHC::Map::Units::PAIM_BOILING_OIL_TARGET_HEIGHT);
            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_OIL_DUMP);
            return;
        case OpenSHC::Map::Units::States::USEN_DISBANDING:
            DAT_UnitsState.disbandUnit(DAT_CurrentUnitSlotID);
            return;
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType <= 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                return;
            } else {
                // an else arm behind a return: the original has this call out of line
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
                return;
            }
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 452;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 428;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Slow[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 500;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 476;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Slow[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 476;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 452;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
            return;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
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
            return;
        }
    }

}
}
