// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Units.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Enums/HitSoundMaterial.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DWORD_00ee105c.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace Map {

    using OpenSHC::DE::SHCDE::eSFX;
    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;
    using OpenSHC::Map::MapType2;
    using OpenSHC::Map::Units::UnitLogicState;
    using OpenSHC::Map::Units::UnitType;
    using OpenSHC::Map::Units::Pathfinding::DestinationNeededEnum;
    using OpenSHC::Map::Units::States::UnitState;
    using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
    using OpenSHC::UI::Enums::MenuViewType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0056C980
    // FUNCTION: STRONGHOLDCRUSADER 0x0056C560
    void Units::UpdateLord()
    {
        int owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        int building = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        int spriteOffset = 0;
        int i;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime == 0
            && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = (short)DAT_GameCore.mapTimeInTicks;
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime = 1;
        }
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isArabLord == 1) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID = 205;
            spriteOffset = 128;
        }
        DAT_GameState.playerDataArray[owner].closestEnemyDistanceToTheLord
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance;
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
            && DAT_UnitsState.units[DAT_CurrentUnitSlotID].dying == 0) {
            DAT_GameSynchronyState.finalResults.finalTimeAlive[owner] = DAT_GameCore.mapTimeInTicks;
        }
        OpenSHC::Map::Units::States::UnitState_LordShort state = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown -= 1;
                if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP) {
            // walking to the campfire
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0)
                    == FALSE) {
                    DAT_UnitsState.setPositionOfUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2,
                        DAT_TileMapState
                            .HeightLayer[DAT_ViewportRenderState
                                             .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2]
                                             .addXgetTile
                                + DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2]);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 129 - spriteOffset;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID) == FALSE) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                = OpenSHC::Map::Units::States::USLO_RESTING_AT_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USLO_RESTING_AT_KEEP) {
            // at the campfire: decide what to do next
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 10) {
                return;
            }
            int random = SEC_RNG.currentNumber2 & 7;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            if (DAT_UnitsState.units[DAT_GameState.playerDataArray[owner].ladyID].state.lady
                == OpenSHC::Map::Units::States::USLA_GOING_TO_GARDEN) {
                random = 8;
            }
            int unit = DAT_UnitsState.findEligibleUnitByTimeAndLocation(DAT_CurrentUnitSlotID, owner,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, 0, 10);
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_RETREATING_TO_KEEP;
            } else if (DAT_GameState.mapAndTime.isInvasionImminent != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_RETREATING_TO_KEEP;
            } else if (DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                > OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_RETREATING_TO_KEEP;
            } else if (DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_RETREATING_TO_KEEP;
            } else if (random == 8) {
                // walk with the lady
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_WALKING_WITH_LADY;
            } else if (random <= 3) {
                int tower = DAT_BuildingsState.canNavigateToDefensiveBuilding(owner,
                    DAT_GameState.playerDataArray[owner]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .xEntry,
                    DAT_GameState.playerDataArray[owner]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        - 1,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID);
                if (tower == 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_WALKING_TO_TOWER;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)tower;
            } else if (unit != 0) {
                // talk to a unit
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_WALKING_TO_PERSON;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                    = (short)unit;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    = DAT_UnitsState.units[unit].uid;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.lord
                    = OpenSHC::Map::Units::States::USLO_TAKING_A_WALK;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::USLO_WALKING_WITH_LADY) {
            // walking with the lady
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            int lady = DAT_GameState.playerDataArray[owner].ladyID;
            if (DAT_UnitsState.units[lady].state.lady != OpenSHC::Map::Units::States::USLA_GOING_TO_GARDEN || lady == 0
                || DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount > 0
                || DAT_GameState.mapAndTime.isInvasionImminent != 0
                || DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                    > OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress < 8) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                    = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].currentIndexInPathPlan + 2;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed > 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 4;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[lady].x, DAT_UnitsState.units[lady].y, 0);
                DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID) == FALSE) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USLO_WALKING_TO_PERSON) {
            // walking to the unit to talk to
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState
                        .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                        .x,
                    DAT_UnitsState
                        .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                        .y,
                    0);
                DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            int target = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
            if (target != 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    == DAT_UnitsState.units[target].uid
                && DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount <= 0
                && DAT_GameState.mapAndTime.isInvasionImminent == 0
                && DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                    <= OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, DAT_UnitsState.units[target].x,
                    DAT_UnitsState.units[target].y);
                if (DAT_DirectionAlgorithmState.distanceHigh < 3) {
                    DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_TALKING_TO_PERSON;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    return;
                }
                if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID) == FALSE) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            // enemies are around: go back to the campfire
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress < 8) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USLO_TAKING_A_WALK) {
            // walking the walls
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount > 0
                    || DAT_GameState.mapAndTime.isInvasionImminent != 0
                    || DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                        > OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                    return;
                }
                if (DAT_UnitsState.planRandomWalkForUnit(DAT_CurrentUnitSlotID, 2, 1, 1) == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                return;
            }
            if (DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount <= 0
                && DAT_GameState.mapAndTime.isInvasionImminent == 0
                && DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                    <= OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                if (DAT_UnitsState.hasUnitStoppedMoving(DAT_CurrentUnitSlotID) == FALSE) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                    = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            // enemies are around: go back to the campfire
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress < 8) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USLO_TALKING_TO_PERSON) {
            // talking to a unit
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress < 8) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
                return;
            }
            DAT_UnitsState.setUnitFacingDirectionTowardsTarget(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 6;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordTalk1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordTalk2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordTalk3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordTalk4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordTalk5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - spriteOffset
                    + 257;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8 - spriteOffset + 249;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate > 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount <= 0
                && DAT_GameState.mapAndTime.isInvasionImminent == 0
                && DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                    <= OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit += 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit < 3) {
                    int unit = DAT_UnitsState.findEligibleUnitByTimeAndLocation(DAT_CurrentUnitSlotID, owner,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, 0,
                        10);
                    if (unit != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                            = OpenSHC::Map::Units::States::USLO_WALKING_TO_PERSON;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                            = (short)unit;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                            = DAT_UnitsState.units[unit].uid;
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                        return;
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::USLO_WALKING_TO_TOWER) {
            // walking to a tower
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .defensePointX,
                    DAT_BuildingsState
                        .buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID]
                        .defensePointY,
                    0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            if (DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount > 0
                || DAT_GameState.mapAndTime.isInvasionImminent != 0
                || DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                    > OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].stepProgress >= 8) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID) == FALSE) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                = OpenSHC::Map::Units::States::USLO_LOOKING_OUT_FROM_TOWER;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USLO_LOOKING_OUT_FROM_TOWER) {
            // looking out from the tower
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .lordLookOutFromTower[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - 7
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
            if (DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount > 0) {
                return;
            }
            if (DAT_GameState.mapAndTime.isInvasionImminent != 0) {
                return;
            }
            if (DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                > OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit >= 2) {
                return;
            }
            // visit another tower
            int tower = DAT_BuildingsState.canNavigateToDefensiveBuilding(owner,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID);
            if (tower == 0) {
                return;
            }
            if (tower == DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord = OpenSHC::Map::Units::States::USLO_WALKING_TO_TOWER;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)tower;
        } else if (state == OpenSHC::Map::Units::States::USLO_RETREATING_TO_KEEP) {
            // retreating to the keep
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                int keep = DAT_GameState.playerDataArray[owner]
                               .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                               .id;
                if (keep <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_WAITING_AT_KEEP;
                    return;
                }
                int x = DAT_BuildingsState.buildings[keep].defensePointX + (SEC_RNG.currentNumber2 & 3);
                int y = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].underFireCounter + SEC_RNG.currentNumber2 & 3)
                    + DAT_BuildingsState.buildings[keep].defensePointY;
                if (DAT_GameSynchronyState.isAIPlayer(DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner) != FALSE
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].underFireCounter
                        > OpenSHC::Map::Units::LRDB_AI_RETREAT_UNDER_FIRE) {
                    if (DAT_GameState.checkKeepEnclosed(owner) != FALSE) {
                        x = DAT_GameState.playerDataArray[owner]
                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                .xEntry;
                        y = DAT_GameState.playerDataArray[owner]
                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                .yEntry;
                    } else {
                        if (DAT_GameState.playerDataArray[owner].totalEnemyRangedTroopValue
                                < OpenSHC::Map::Units::LRDB_SAFE_ENEMY_RANGED_TROOP_VALUE
                            && DAT_GameState.playerDataArray[owner].totalEnemyTroopValue
                                < OpenSHC::Map::Units::LRDB_SAFE_ENEMY_TROOP_VALUE) {
                            x = DAT_GameState.playerDataArray[owner]
                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                    .xEntry;
                            y = DAT_GameState.playerDataArray[owner]
                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                    .yEntry;
                            int enemy = DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastAttackerUnitID;
                            if (enemy != 0) {
                                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                                    DAT_UnitsState.units[enemy].x, DAT_UnitsState.units[enemy].y, x, y);
                                if (DAT_DirectionAlgorithmState.distanceHigh < 30) {
                                    // fight the enemy close to the campfire
                                    x = DAT_UnitsState.units[enemy].x;
                                    y = DAT_UnitsState.units[enemy].y;
                                }
                            }
                        }
                    }
                }
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID, x, y, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID) == FALSE) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord = OpenSHC::Map::Units::States::USLO_WAITING_AT_KEEP;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        } else if (state == OpenSHC::Map::Units::States::USLO_WAITING_AT_KEEP) {
            // waiting at the keep
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_GameState.playerDataArray[owner].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].xEntry,
                DAT_GameState.playerDataArray[owner]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                    .yEntry);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                DAT_DirectionAlgorithmState.orientation = 4;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection
                = (short)DAT_DirectionAlgorithmState.orientation;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .lordWaitAtKeep[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - spriteOffset
                    + 169;
            } else {
                int turn;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 1) {
                    turn = 0;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 2) {
                    turn = 1;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 3) {
                    turn = 2;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 4) {
                    turn = -1;
                } else {
                    // the last arm stays a ternary: as one more `else if` it compiles differently
                    turn = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 5 ? -2 : 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected - spriteOffset
                    + 169 + turn;
                if (DAT_UnitHasBecomeIdle == 0) {
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_GameState.playerDataArray[owner].totalEnemyUnitsCount > 0
                || DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                || DAT_GameState.mapAndTime.isInvasionImminent != 0
                || DAT_GameState.mapAndTime.lionCount + DAT_GameState.mapAndTime.cageDogCount
                    > OpenSHC::Map::Units::LRDB_DANGEROUS_ANIMALS_LIMIT) {
                int keep = DAT_GameState.playerDataArray[owner]
                               .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                               .id;
                if (keep == 0) {
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].underFireCounter
                        > OpenSHC::Map::Units::LRDB_AI_RETREAT_UNDER_FIRE
                    && DAT_GameState.checkKeepEnclosed(owner) != FALSE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                    return;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].underFireCounter
                    > OpenSHC::Map::Units::LRDB_AI_RETREAT_UNDER_FIRE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_RETREATING_TO_KEEP;
                    return;
                }
                if ((short)DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile] == keep) {
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
        } else if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
            || state == OpenSHC::Map::Units::States::US_WANDER_RANDOMLY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID) != FALSE) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            }
            if (DAT_UnitsState.handleUnitMovementWhenTargetingBuildings(DAT_CurrentUnitSlotID) <= 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL;
        } else if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented != FALSE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 8) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_LORD_SWING);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented != FALSE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 10) {
                int hurtSFX = DAT_TileMapState.getBuildingHurtSFXID(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile);
                if (hurtSFX == OpenSHC::Map::Enums::HSM_WOOD) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_WOOD);
                } else if (hurtSFX == OpenSHC::Map::Enums::HSM_STONE) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_ATTACK_STONE);
                }
            }
            DAT_UnitsState.setUnitFacingDirectionForTargetXandY(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordMelee1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordMelee2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordMelee3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .lordMelee2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8 - spriteOffset + 441;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate >= 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall > 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall = 0;
            }
            int isWall = DAT_TileMapState.LogicLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                & OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
            int damage;
            if (isWall != 0) {
                damage = OpenSHC::Map::Units::BDBU_LORD_WALL;
            } else {
                building = (short)DAT_TileMapState
                               .BuildingLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile];
                if (building <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                        = DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                        ? OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP
                        : OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    return;
                }
                damage = DAT_BuildingDefinedData.IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                        != FALSE
                    ? OpenSHC::Map::Units::BDBU_LORD_GATE_OR_TOWER
                    : OpenSHC::Map::Units::BDBU_LORD_OTHER;
            }
            if (DAT_TileMapState.processDamageToBuildingWithoutUnit(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY, damage,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].nextAttackHurtsWall,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, TRUE)
                != FALSE) {
                // the building has been destroyed
                if (isWall != 0 && DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1) != 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = 0;
                if (DAT_TribesState.moveUnitToBehaviorTarget(
                        DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)
                    == 0) {
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.lord
                            = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                    }
                }
            } else {
                int attacker = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[attacker] == -1) {
                    // AI players give up on walls that are too dangerous
                    if (isWall != 0) {
                        if (DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                    [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                            .currentPlayerID_OR_attackedPlayerID_OR_one]
                                    [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                                > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                    + OpenSHC::Map::Units::ABAG_WALL_PATH_COST_MARGIN
                            && DAT_UnitsState.setDestinationNearTargetedBuilding(DAT_CurrentUnitSlotID, 1) != 0) {
                            return;
                        }
                    } else if (DAT_BuildingDefinedData
                                   .IsGateOrTowerArray[DAT_BuildingsState.buildings[building].buildingType]
                            != FALSE
                        && DAT_TileMapState.SEC_PathfindingCostTileMap1105
                                [DAT_TroopValueState.attackInfo.playerInfo[attacker - 1]
                                        .currentPlayerID_OR_attackedPlayerID_OR_one]
                                [DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile]
                            > DAT_TroopValueState.attackInfo.playerInfo[attacker - 1].minHackPathCost
                                + OpenSHC::Map::Units::ABAG_GATE_OR_TOWER_PATH_COST_MARGIN
                        && DAT_TribesState.moveUnitToBehaviorTarget(
                               DAT_CurrentUnitSlotID, DAT_UnitsState.units[DAT_CurrentUnitSlotID].behaviorTargetType)
                            == 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                            = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.generic;
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID) != FALSE) {
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR) {
                    for (i = 1; i < countof(DAT_GameState.playerDataArray); ++i) {
                        if (owner != i && DAT_GameState.playerDataArray[i].isEnemyLordKilled == 0) {
                            DAT_GameState.playerDataArray[i].isEnemyLordKilled = 1;
                        }
                    }
                    if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CUSTOM_MAP
                        || DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_JUST_BUILD) {
                        DAT_GameState.playerDataArray[owner].lordKilledByPlayerID = 10;
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID != 0
                            && DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                                != DAT_GameSynchronyState.currentPlayerSlotID) {
                            DAT_GameState.playerDataArray[owner].lordKilledByPlayerID
                                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID;
                        }
                    }
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lordDeathProcessedStatus != 99) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].lordDeathProcessedStatus = 99;
                owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID;
                int victim = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
                DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[victim]
                    = DAT_GameState.mapAndTime.month + DAT_GameState.mapAndTime.year * 12;
                if (owner != 0 && DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                    // the killer takes a part of the gold and goods of the victim
                    int gold = DAT_GameState.playerDataArray[victim].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                        * OpenSHC::Map::Units::LDLT_PERCENTAGE / 100;
                    if (gold < OpenSHC::Map::Units::LDLT_MIN_GOLD) {
                        gold = OpenSHC::Map::Units::LDLT_MIN_GOLD;
                    } else if (gold > OpenSHC::Map::Units::LDLT_MAX_GOLD) {
                        gold = OpenSHC::Map::Units::LDLT_MAX_GOLD;
                    }
                    DAT_GameSynchronyState.finalResults.finalKilledLords[owner] += 1;
                    DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_GOLD] += gold;
                    int looted = 0;
                    for (i = 0; i < countof(DAT_UnitPropertiesDefinedData.lordLootResourceTypes); ++i) {
                        int resource = DAT_UnitPropertiesDefinedData.lordLootResourceTypes[i];
                        int amount = DAT_GameState.playerDataArray[victim].currentResources[resource]
                            * OpenSHC::Map::Units::LDLT_PERCENTAGE / 100;
                        DAT_GameState.playerDataArray[owner].startResources[resource] += amount;
                        looted += amount;
                    }
                    if (looted > 0) {
                        DAT_GameState.playerDataArray[owner].goodsBannerScrollX = 0;
                        DAT_GameState.playerDataArray[owner].goodsPopupType = 2;
                        DAT_GameState.playerDataArray[owner].textYOffset = 60;
                        DAT_GameState.playerDataArray[owner].goodsDeliveryDelay = 160;
                    }
                    DAT_GameSynchronyState.finalResults.finalGold[owner] += gold;
                    DAT_GameCore.countdown = 1;
                    if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CAMPAIGN_MISSION
                        || ((DAT_GameCore.missionNumber1to20 != 19 || victim != 3)
                            && (DAT_GameCore.missionNumber1to20 != 17 || victim != 2))) {
                        _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 40));
                        DAT_GameSynchronyState.addChatMessageToDisplayList(
                            owner, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                        // "%s %d %s"
#ifdef UNICODE
                        OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage,
                            TEXT(S__S__D__S_005ABED0),
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 41),
                            gold,
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 42));
#else
                        OpenSHC::OS::_sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__d__s_005abed0,
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 41),
                            gold,
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 42));
#endif
                        DAT_GameSynchronyState.addChatMessageToDisplayList(owner, 0);
                        DAT_AICState.playPlayerKilledBiksFromKilledAndKillerPlayer(
                            owner, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                    }
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .lordDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 764 - spriteOffset;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame - spriteOffset + 736;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented != FALSE
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 16) {
                if (owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_SFXState.playWAVSFX("general_warning1.wav");
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                    == DAT_GameSynchronyState.currentPlayerSlotID) {
                    int victorySpeech = SEC_RNG.currentNumber1 % 3;
                    if (victorySpeech == 0) {
                        DAT_SFXState.playWAVSFX("general_victory3.wav");
                    } else if (victorySpeech == 1) {
                        DAT_SFXState.playWAVSFX("general_victory4.wav");
                    } else if (victorySpeech == 2) {
                        DAT_SFXState.playWAVSFX("general_victory5.wav");
                    }
                }
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else {
            if (state == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .lordMelee1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 1) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .lordMelee2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 2) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .lordMelee3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 3) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                        = (char)DAT_UnitPropertiesDefinedData.animationFrames
                              .lordMelee2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8 - spriteOffset + 441;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented != FALSE
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 7) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_LORD_SWING);
                    // warn the player that his lord is fighting
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                        && timeGetTime() - DWORD_00ee105c > 120000) {
                        int const enemyID = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID;
                        if (enemyID != 0 && DAT_UnitsState.units[enemyID].isStalked == 0
                            && DAT_UnitsState.units[enemyID].state.generic
                                == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                            // "General_Warning12.wav"
                            DAT_SFXState.playWAVSFX(s_General_Warning12_wav_005abe58);
                            DWORD_00ee105c = timeGetTime();
                        }
                    }
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID != 0
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented != FALSE) {
                    int const attackedUnitID = DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackedUnitID;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 12) {
                        DAT_UnitsState.playHurtSFXForUnit(attackedUnitID);
                    }
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 10
                        && DAT_UnitsState.units[attackedUnitID].unitType == OpenSHC::Map::Units::UT_LORD) {
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                            DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STEEL1);
                    }
                }
                if (DAT_UnitHasBecomeIdle == 0) {
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate += 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate >= 4) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.resumeMovementIfNoAttackTarget(DAT_CurrentUnitSlotID);
                return;
            }
            if (state != OpenSHC::Map::Units::States::US_DISAPPEAR) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown += 1;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                DAT_GameState.processUnitLossStatistic(owner, DAT_CurrentUnitSlotID);
                if (owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameState.mapAndTime.hitsDealtToPlayerArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                            .lastEncounteredEnemyPlayerID] += 1;
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].lastEncounteredEnemyPlayerID
                    == DAT_GameSynchronyState.currentPlayerSlotID) {
                    DAT_GameState.mapAndTime.emenyHitArray[owner] += 1;
                }
            }
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                return;
            }
            // the player is defeated
            DAT_GameState.playerDataArray[owner].lordKilledByPlayerID = 1;
            DAT_SFXState.playSFXAtLocationFullVolume(
                DAT_GameState.playerDataArray[owner].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].xEntry,
                DAT_GameState.playerDataArray[owner].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].yEntry,
                OpenSHC::DE::SHCDE::FX_DECIMATE);
            DAT_GameState.playerDataArray[owner].defeatedKeepEntryX
                = (short)DAT_GameState.playerDataArray[owner]
                      .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                      .xEntry;
            DAT_GameState.playerDataArray[owner].commemorationShrinePlacementCountdown = 5;
            DAT_GameState.playerDataArray[owner].defeatedKeepEntryY
                = (short)DAT_GameState.playerDataArray[owner]
                      .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                      .yEntry;
            DAT_GameState.destroyPlayerCompletely(owner);
            if (owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = OpenSHC::UI::Enums::BASMTT_HUNTERSHUT;
            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
        }
    }

}
}
