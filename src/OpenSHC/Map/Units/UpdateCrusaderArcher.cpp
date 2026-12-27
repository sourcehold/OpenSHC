#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/PitchDitchState.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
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

    using OpenSHC::Map::Units::States::UnitState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0055AC20
    // FUNCTION: STRONGHOLDCRUSADER 0x0055A800
    void Units::UpdateCrusaderArcher()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].currentArchers++;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime == 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = (short)DAT_GameCore.mapTimeInTicks;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRangedUnit = 1;
        DAT_TribesState.addUnitToNewTribe(DAT_CurrentUnitSlotID);
        int building = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
            && DAT_TileMapState.pitchDitches[building].state > OpenSHC::Map::PDS_READY) {
            // the pitch is already burning
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
        }
        switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher) {
        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_RALLYING;
                if (DAT_BuildingsState.isSpaceAvailableAtUnitRallyPoint(owner, 0, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].rallyingUnitCounts[0]++;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_DIG_MOAT) {
                int const moat
                    = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(owner, DAT_CurrentUnitSlotID, 1);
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                == OpenSHC::Map::Units::UIT_FILL_MOAT) {
                int const moat
                    = DAT_TileMapState.findNearestFriendlyMoatTileForDigging(owner, DAT_CurrentUnitSlotID, 2);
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
            if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_LAND)
                && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                        = OpenSHC::Map::Units::States::USCA_DRAWING_ARROW;
                    DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                }
            } else if (DAT_GameState.playerDataArray[owner].aiHoldBackTicks > 0
                && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                        > OpenSHC::Map::Units::CEDI_NEARBY
                    || DAT_GameState.playerDataArray[owner].aiHoldBackTicks
                        == OpenSHC::Map::Units::AIHB_ALL_AI_PLAYERS_TICKS)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                    = OpenSHC::Map::Units::States::USCA_CHEERING;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_NEARBY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                    = OpenSHC::Map::Units::States::USCA_IDLING_RELAXED;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                > OpenSHC::Map::Units::CEDI_RANGED_ATTACK) {
                // the original has this arm although it can never be true behind the CEDI_NEARBY test above
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                    = OpenSHC::Map::Units::States::USCA_IDLING_ALERT;
            } else if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                        = OpenSHC::Map::Units::States::USCA_DRAWING_ARROW;
                    DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                    = OpenSHC::Map::Units::States::USCA_IDLING_ALERT;
            }
            return;
        case OpenSHC::Map::Units::States::US_RALLYING:
            // gathering at the rally point
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
                if (((int)DAT_GameCore.mapTimeInTicks + DAT_CurrentUnitSlotID)
                        % OpenSHC::Map::Units::UICI_TICKS_BETWEEN_CHECKS
                    == 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                            <= OpenSHC::Map::Units::CEDI_RANGED_ATTACK
                        && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                            = OpenSHC::Map::Units::States::USCA_DRAWING_ARROW;
                    } else if (DAT_BuildingsState.isSpaceAvailableAtUnitRallyPoint(owner, 0, DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                            DAT_BuildingsState.DAT_TempYOffset, 0);
                    }
                }
            }
            DAT_GameState.playerDataArray[owner].rallyingUnitCounts[0]++;
            return;
        case OpenSHC::Map::Units::States::USCA_MOVING_LEGACY:
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
        case OpenSHC::Map::Units::States::US_REPOSITION_TO_SHOOT:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            // arms storing the same values: the original keeps them apart
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementRunUpTime != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].rallyMode != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isMatchingSpeed) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].chasedEnemyUnitID == 0) {
                // running
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 1;
            }
            if ((DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].rallyMode != 0
                    || DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1)
                && DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].unitStance
                    != OpenSHC::Map::Units::Behavior::USE_STAND_GROUND
                && DAT_CurrentUnitSlotID == DAT_UnitsState.units[DAT_CurrentUnitSlotID].selectionTargetUnitID
                && ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks)
                       & 31)
                    == 0
                && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                if (target > 0) {
                    // the leader of a moving group shoots at an enemy: the whole group shoots
                    DAT_TribesState.giveTribeAnInstruction(DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID,
                        OpenSHC::Map::Units::UIT_RANGED_SHOOT_UNIT, target, DAT_UnitsState.units[target].uid, 0);
                    return;
                }
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBeforeUpdate
                    == OpenSHC::Map::Units::States::US_REPOSITION_TO_SHOOT) {
                    DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
                        // a ternary: the original picks the state without a branch
                        ? OpenSHC::Map::Units::States::USCA_DRAWING_ARROW
                        : OpenSHC::Map::Units::States::US_REPOSITION_TO_SHOOT;
                }
                if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].tribeBehaviorType
                    == OpenSHC::Map::Units::STBT_0x400) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                }
            }
            if (DAT_UnitsState.handleUnitMovementWhenTargetingBuildings(DAT_CurrentUnitSlotID) > 0) {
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
            }
            return;
        case OpenSHC::Map::Units::States::US_APPEAR: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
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
            return;
        }
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .crusaderArcherMelee1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 793;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 785
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile;
            int const isWall = DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_WALL_OR_GATEHOUSE;
            // set in each arm below: one value for a wall, two for a building
            int damage;
            if (isWall != 0) {
                damage = OpenSHC::Map::Units::BDBU_ARCHER_WALL;
            } else {
                building = DAT_TileMapState.BuildingLayer[tile];
                if (building <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                damage = DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                    // a ternary: the original picks the damage without a branch
                    ? OpenSHC::Map::Units::BDBU_ARCHER_GATE_OR_TOWER
                    : OpenSHC::Map::Units::BDBU_ARCHER_OTHER;
            }
            if (DAT_TileMapState.processDamageToBuildingWithoutUnit(tile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, damage,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE)) {
                // the building has been destroyed
                if (isWall != 0) {
                    if (DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                        return;
                    }
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
            } else {
                // read again, not `owner`: the original loads the owner from the unit here
                int const attacker = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[attacker] == -1) {
                    // AI players give up on walls that are too dangerous
                    if (isWall != 0) {
                        if (DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                + OpenSHC::Map::Units::ABAG_WALL_PATH_COST_MARGIN) {
                            if (DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                                return;
                            }
                        }
                    } else if (DAT_BuildingDefinedData
                                   .IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                        && DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                + OpenSHC::Map::Units::ABAG_GATE_OR_TOWER_PATH_COST_MARGIN) {
                        if (!DAT_TribesState.moveUnitToBehaviorTarget(DAT_CurrentUnitSlotID,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                        }
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        }
        case OpenSHC::Map::Units::States::USCA_DIGGING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_DIG_MOAT: {
            // digging a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DIG_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                int const digY = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                     .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
                int const digX = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                     .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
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
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1049;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1041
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
                // compared with 1, as the original does (a truth test loses the match)
                if (DAT_TileMapState.advanceMoatDigProgress(DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileTarget)
                    == 1) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        }
        case OpenSHC::Map::Units::States::USCA_FILLING_MOAT_LEGACY:
        case OpenSHC::Map::Units::States::US_FILL_MOAT: {
            // filling a moat
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FILL_MOAT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            int const digY
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
            int const digX = DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                 .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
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
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1049;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1041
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
            return;
        }
        case OpenSHC::Map::Units::States::US_CLIMBING_LADDER:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 889;
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        case OpenSHC::Map::Units::States::USCA_DRAWING_ARROW:
            // drawing an arrow
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .crusaderArcherDrawArrow[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                    = OpenSHC::Map::Units::States::USCA_AIMING;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 249
                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            return;
        case OpenSHC::Map::Units::States::USCA_AIMING: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .x,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .y);
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                == OpenSHC::Map::Units::UIT_LIGHT_PITCH) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_TileMapState
                        .pitchDitches[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .x,
                    DAT_TileMapState
                        .pitchDitches[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .y);
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit == -2) {
                DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX / 8,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY / 8);
            } else {
                DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit);
            }
            // aim level, up or down
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherAimLevel[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 313
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherAimUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 441
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherAimDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 537
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
            if (target >= 0) {
                if (DAT_UnitsState.units[target].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID != DAT_UnitsState.units[target].uid
                    || DAT_UnitsState.units[target].dying != 0) {
                    if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        return;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX
                    = DAT_UnitsState.units[target].microXPosition;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY
                    = DAT_UnitsState.units[target].microYPosition;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ
                    = DAT_UnitsState.units[target].terrainOrClimbHeight + DAT_UnitsState.units[target].buildingHeight;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                = OpenSHC::Map::Units::States::USCA_SHOOTING;
            return;
        }
        case OpenSHC::Map::Units::States::USCA_SHOOTING:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            // each arm reads the same table, only the sprite differs: the original keeps the arms apart
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherShoot[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 377
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherShoot[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 473
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].aimElevation_OR_lifetimeTicks == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherShoot[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 569
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
                }
            }
            if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 6
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented)
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].forceShotPending) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].forceShotPending = false;
                int const target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                int heightOffset = OpenSHC::Map::Units::PAIM_TARGET_POINT_HEIGHT;
                // `> -1` where the aim state has `>= 0`: the original compares with -1 here
                if (target > -1) {
                    int const flightTime = DAT_EntityState.computeLineOfSightDistanceEitherDirection(
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microXPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].microYPosition,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                            + OpenSHC::Map::Units::PAIM_SHOOTER_HEIGHT
                            + DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight,
                        DAT_UnitsState.units[target].microXPosition, DAT_UnitsState.units[target].microYPosition,
                        DAT_UnitsState.units[target].terrainOrClimbHeight + OpenSHC::Map::Units::PAIM_TARGET_UNIT_HEIGHT
                            + DAT_UnitsState.units[target].buildingHeight);
                    OpenSHC::Map::Entities::EntityType projectile = OpenSHC::Map::Entities::ET_ARROW_AND_DEFAULT;
                    if (DAT_EntityState.isBrazierNearby(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight)) {
                        // light the arrow at the brazier
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isNearBrazier = true;
                        projectile = (OpenSHC::Map::Entities::EntityType)91;
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                            heightOffset = 0;
                        }
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_LIGHT_PITCH) {
                            projectile = (OpenSHC::Map::Entities::EntityType)93;
                            heightOffset = 0;
                        }
                    }
                    if (flightTime <= 0
                        || DAT_UnitsState.units[target].uid != DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID
                        || DAT_UnitsState.units[target].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                        || DAT_UnitsState.units[target].dying != 0) {
                        if (!DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                        } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.crusaderArcher
                                = OpenSHC::Map::Units::States::USCA_AIMING;
                        }
                    } else {
                        DAT_UnitsState.prepareProjectileTarget(DAT_CurrentUnitSlotID, target, flightTime);
                        DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, projectile,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ + heightOffset);
                        if (projectile == (OpenSHC::Map::Entities::EntityType)91
                            || projectile == (OpenSHC::Map::Entities::EntityType)93) {
                            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_FLAME_ARROW);
                        } else {
                            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ARROW_FIRE);
                        }
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 0;
                    }
                } else {
                    // set in each arm below: the height of the shot or of the pitch ditch
                    int targetZ;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        != OpenSHC::Map::Units::UIT_LIGHT_PITCH) {
                        DAT_UnitsState.prepareProjectileTarget(
                            DAT_CurrentUnitSlotID, -1, OpenSHC::Map::Units::PAIM_DEFAULT_FLIGHT_TIME);
                        targetZ = DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetZ
                            + OpenSHC::Map::Units::PAIM_TARGET_POINT_HEIGHT;
                    } else {
                        targetZ = DAT_TileMapState.HeightLayer[DAT_TileMapState
                                          .pitchDitches[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                                  .targetID_OR_targetBuildingID]
                                          .tile]
                            + 4;
                    }
                    OpenSHC::Map::Entities::EntityType projectile = (OpenSHC::Map::Entities::EntityType)24;
                    if (DAT_EntityState.isBrazierNearby(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight
                                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingHeight)) {
                        // light the arrow at the brazier
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isNearBrazier = true;
                        projectile = (OpenSHC::Map::Entities::EntityType)92;
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_LIGHT_PITCH) {
                            projectile = (OpenSHC::Map::Entities::EntityType)93;
                        }
                    }
                    DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, projectile,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroX,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].shootTargetMicroY, targetZ);
                    if (projectile == (OpenSHC::Map::Entities::EntityType)92
                        || projectile == (OpenSHC::Map::Entities::EntityType)93) {
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_FLAME_ARROW);
                    } else {
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ARROW_FIRE);
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        case OpenSHC::Map::Units::States::USCA_CHEERING:
            // cheering
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 == 0
                && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_LAND)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 1;
                DAT_UnitHasBecomeIdle = 1;
            }
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                DAT_UnitsState.setUnitFacingDirectionBasedOnBuilding(
                    DAT_CurrentUnitSlotID, DAT_GameState.mapAndTime.signpostIDs[0]);
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .crusaderArcherCheer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber]
                * 4;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 641;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 640
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 5) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            return;
        case OpenSHC::Map::Units::States::USCA_IDLING_ALERT:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 == 0
                && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                        == OpenSHC::Map::Units::UIT_ATTACK_LAND)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 1;
                DAT_UnitHasBecomeIdle = 1;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                // standing up
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .archerStandUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 704;
                }
            } else {
                if ((DAT_CurrentUnitSlotID & 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = DAT_UnitPropertiesDefinedData.animationFrames.crusaderArcherIdleStanding1
                              [DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = DAT_UnitPropertiesDefinedData.animationFrames.crusaderArcherIdleStanding2
                              [DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 689;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 688;
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            return;
        case OpenSHC::Map::Units::States::USCA_IDLING_RELAXED:
            // idling, sitting down now and then
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 10;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = DAT_CurrentUnitSlotID & 15;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance < OpenSHC::Map::Units::CEDI_NEARBY
                || (DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 == 0
                    && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                        || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                            == OpenSHC::Map::Units::UIT_ATTACK_LAND))) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3f8 = 1;
                DAT_UnitHasBecomeIdle = 1;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                // sitting down
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherSitDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 704;
                }
                // a selected archer in a single player game stops idling
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected != 0
                    && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitHasBecomeIdle = 1;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106) {
                // sitting: substates 106 and 107 play their two tables in turn
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherSitting1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 107;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 704;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected != 0
                    && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitHasBecomeIdle = 1;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 107) {
                // sitting, the second table
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherSitting2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 704;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected != 0
                    && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitHasBecomeIdle = 1;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                // standing up
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .archerStandUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 704;
                }
            } else {
                // standing
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber
                    > (DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 31) * 4 + 2) {
                    DAT_UnitHasBecomeIdle = 1;
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                    <= OpenSHC::Map::Units::CEDI_NEARBY
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType
                    == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_LIGHT_PITCH
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected != 0
                && DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 100;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
                }
                return;
            }
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated == 0
                && (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile]
                       & (LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_WALL_OR_GATEHOUSE))
                    == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 101;
                return;
            }
            if ((DAT_TileMapState.LogicLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile]
                    & (LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_WALL_OR_GATEHOUSE))
                    != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 100;
            }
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
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_02: {
            // falling off a wall
            int direction = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4;
            int const groundHeight = DAT_TileMapState.HeightLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile];
            if (direction >= 8) {
                direction -= 8;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .deathFallingOffWall[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = direction + 976 + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 3) {
                int const drop = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber - 3;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight > drop + groundHeight) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight -= drop;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].terrainOrClimbHeight = groundHeight;
                }
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        }
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 744;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 720;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 768;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 744;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 792;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 768;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 4) {
                DAT_UnitsState.playHurtSFXForUnit(DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID);
            }
            // `== 0` is covered by `!= 1`: the original tests both
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0
                || DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate != 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherMelee1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .crusaderArcherMelee2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 793;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 785
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            return;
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
            return;
        }
    }

}
}
