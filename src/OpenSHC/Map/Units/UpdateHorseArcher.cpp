#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Enums/HitSoundMaterial.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0057AF70
    // FUNCTION: STRONGHOLDCRUSADER 0x0057AB50
    void Units::UpdateHorseArcher()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        // zeroed on its declaration: the original keeps 4 bytes of frame for it; zeroed in the wall arm there is none
        int building = 0;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID == 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 1;
        }
        DAT_GameState.playerDataArray[owner].armySize++;
        DAT_GameState.playerDataArray[owner].countHorseArchers++;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlaySpriteID = OpenSHC::IO::Graphics::GID_BODY_HORSE_ARCHER_TOP;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isRangedUnit = 1;
        DAT_TribesState.addUnitToNewTribe(DAT_CurrentUnitSlotID);
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].displayColorPlayerID = owner;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = DAT_CurrentUnitSlotID & 7;
        switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.horseArcher) {
        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_RALLYING;
                if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 11, DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                        DAT_BuildingsState.DAT_TempYOffset, 0);
                }
                DAT_GameState.playerDataArray[owner].countRelatedToHorseArchers++;
                return;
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
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.horseArcher
                        = OpenSHC::Map::Units::States::USHA_SHOOTING_STANDING;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootingVariation = 4;
                    DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                    < OpenSHC::Map::Units::CEDI_RANGED_ATTACK
                && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    != OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.horseArcher
                        = OpenSHC::Map::Units::States::USHA_SHOOTING_STANDING;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootingVariation = 4;
                    DAT_UnitsState.ifOnADefensiveStructureSetDestinationInDirectionOfTarget(DAT_CurrentUnitSlotID);
                }
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.horseArcher
                    = OpenSHC::Map::Units::States::USHA_IDLING;
            }
            break;
        case OpenSHC::Map::Units::States::US_RALLYING:
            // gathering at the keep
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
                if ((int)(DAT_GameCore.mapTimeInTicks + DAT_CurrentUnitSlotID)
                        % OpenSHC::Map::Units::UICI_TICKS_BETWEEN_CHECKS
                    == 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                            <= OpenSHC::Map::Units::CEDI_RANGED_ATTACK
                        && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.horseArcher
                            = OpenSHC::Map::Units::States::USHA_SHOOTING_STANDING;
                        DAT_GameState.playerDataArray[owner].countRelatedToHorseArchers++;
                        return;
                    }
                    if (DAT_BuildingsState.getKeepLocationForAIUnit(owner, 11, DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset,
                            DAT_BuildingsState.DAT_TempYOffset, 0);
                    }
                }
            }
            DAT_GameState.playerDataArray[owner].countRelatedToHorseArchers++;
            break;
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].rallyMode != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isMatchingSpeed) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 2;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootingVariation = 0;
                if (DAT_TribesState.tribes[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID].tribeBehaviorType
                    == OpenSHC::Map::Units::STBT_0x400) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                }
                if (DAT_UnitsState.handleUnitMovementWhenTargetingBuildings(DAT_CurrentUnitSlotID) > 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL;
                }
            } else {
                // shoot while riding
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootCheckInterval++;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootCheckInterval
                    > OpenSHC::Map::Units::HRSA_CHECK_INTERVAL_TICKS) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootCheckInterval = 0;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootingVariation == 0
                        && DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                            < OpenSHC::Map::Units::CEDI_RANGED_ATTACK
                        && DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].horseArcherShootingVariation = 4;
                    }
                }
            }
            OpenSHC::Map::Units::UpdateHorseArcher_DoShooting(DAT_CurrentUnitSlotID);
            break;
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
            break;
        }
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL: {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherHorseMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherRiderMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 15) {
                OpenSHC::Map::Enums::HitSoundMaterialInt const material = DAT_TileMapState.getBuildingHurtSFXID(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile);
                if (material == OpenSHC::Map::Enums::HSM_WOOD) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_WOOD);
                } else if (material == OpenSHC::Map::Enums::HSM_STONE) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_STONE);
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile;
            int const isWall = DAT_TileMapState.LogicLayer[tile] & OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
            int damage;
            if (isWall != 0) {
                damage = OpenSHC::Map::Units::BDBU_HORSE_ARCHER_WALL;
            } else {
                building = DAT_TileMapState.BuildingLayer[tile];
                if (building <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                if (DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]) {
                    damage = OpenSHC::Map::Units::BDBU_HORSE_ARCHER_GATE_OR_TOWER;
                } else {
                    damage = OpenSHC::Map::Units::BDBU_HORSE_ARCHER_OTHER;
                }
            }
            if (DAT_TileMapState.processDamageToBuildingWithoutUnit(tile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, damage,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE)) {
                // the building has been destroyed
                if (isWall != 0 && DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (!DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                }
            } else {
                int const attacker = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[attacker] == -1) {
                    // AI players give up on walls, gates and towers that are too dangerous
                    if (isWall != 0) {
                        if (DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                    [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                            .currentPlayerID_OR_attackedPlayerID_OR_one]
                                    [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                                > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                    + OpenSHC::Map::Units::ABAG_WALL_PATH_COST_MARGIN
                            && DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1)) {
                            return;
                        }
                    } else if (DAT_BuildingDefinedData
                                   .IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                        && DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                + OpenSHC::Map::Units::ABAG_GATE_OR_TOWER_PATH_COST_MARGIN
                        && !DAT_TribesState.moveUnitToBehaviorTarget(
                            DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            break;
        }
        case OpenSHC::Map::Units::States::USHA_SHOOTING_STANDING:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            OpenSHC::Map::Units::UpdateHorseArcher_DoShooting(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::US_MELEE_ATTACK:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 7
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 16) {
                    DAT_UnitsState.playHurtSFXForUnit(DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID);
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 5
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 14) {
                    int const type
                        = DAT_UnitsState.units[DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID].unitType;
                    if (type == OpenSHC::Map::Units::UT_E_SPEAR || type == OpenSHC::Map::Units::UT_E_PIKE
                        || type == OpenSHC::Map::Units::UT_LORD || type == OpenSHC::Map::Units::UT_E_MACE
                        || type == OpenSHC::Map::Units::UT_E_SWORD || type == OpenSHC::Map::Units::UT_E_KNIGHT) {
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STEEL1);
                    }
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 4
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 13) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_SWISH);
                }
            }
            // horse
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherHorseMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            // rider
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherRiderMelee[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::USHA_IDLING:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 5;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 10;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].SA = 1;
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
            // horse
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherHorseIdle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 592;
            }
            // rider
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherRiderIdle[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 592;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            DAT_UnitsState.moveToFreeTileNearby(DAT_CurrentUnitSlotID);
            break;
        case OpenSHC::Map::Units::States::US_UNKNOWN_108:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            break;
        case OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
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
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death26[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 666;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 640;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 666;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 640;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            if (!DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_HORSE_DIE);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 15) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_HORSE_FALL);
            }
            break;
        case OpenSHC::Map::Units::States::US_DEATH_02:
        case OpenSHC::Map::Units::States::US_DEATH_03:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 640;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 616;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID = 640;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].overlayImageID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 616;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            if (!DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_HORSE_DIE);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 15) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_HORSE_FALL);
            }
            break;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
                if (owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameState.mapAndTime.hitsDealtToPlayerArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .lastEncounteredEnemyPlayerID]++;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                    == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameState.mapAndTime.emenyHitArray[owner]++;
                }
            }
            // free the horse's place in the stables
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingID != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingUID
                    == DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingID].uid) {
                // through one pointer: with the building indexed in each access the count's store does not sink
                OpenSHC::Map::Buildings::Building* const stables
                    = &DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].supplyBuildingID];
                if (stables->numberOfAnimals > 0) {
                    stables->numberOfAnimals--;
                    stables->garrisonTarget_OR_tetheredUnitCount--;
                }
            }
            break;
        }
    }

}
}
