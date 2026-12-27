#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitState_WheatFarmer.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005525F0
    // FUNCTION: STRONGHOLDCRUSADER 0x005521D0
    void Units::UpdateWheatFarmer()
    {
        int const farm = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USWF_WAITING_FOR_FIELD_WORK;
        OpenSHC::Map::Units::States::UnitState_WheatFarmerShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 0) {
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
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
            return;
        }
        if (state == OpenSHC::Map::Units::States::USWF_WAITING_FOR_FIELD_WORK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .wheatFarmerIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .wheatFarmerIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 768;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 768;
            }
            // read once: the original keeps the flag in a register across the call
            int const idle = DAT_UnitHasBecomeIdle;
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, idle, 0)) {
                return;
            }
            if (idle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (!DAT_BuildingsState.isFarmTileReadyForWheatStageChange(farm)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = DAT_BuildingsState.buildings[farm].farmerNextState;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                    = OpenSHC::Map::Units::States::USWF_WAITING_FOR_FIELD_WORK;
                return;
            }
            DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                = DAT_BuildingsState.farmerDestinationTile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = DAT_BuildingsState.farmerDestinationTile;
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE) {
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                != OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET) {
                if (OpenSHC::Map::Units::UpdateWorker_ConsiderTakingABreak(DAT_CurrentUnitSlotID)) {
                    return;
                }
                if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                    return;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = OpenSHC::Map::Units::States::USWF_WAITING_FOR_FIELD_WORK;
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH) {
            // walking to the field to plough
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].currentIndexInPathPlan
                    < DAT_UnitsState.units[DAT_CurrentUnitSlotID].totalSizeOfPathPlan
                // a ternary: the original picks the frame offset without a branch
                ? 1
                : 129;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer = OpenSHC::Map::Units::States::USWF_PLOUGHING;
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition;
            DAT_UnitHasBecomeIdle = 0;
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                tile
                    - DAT_ViewportRenderState
                        .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                        .addXgetTile,
                DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                DAT_DirectionAlgorithmState.orientation = 4;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_PLOUGHING) {
            // ploughing
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopFrame16 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .wheatFarmerPlough[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 129;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 129
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 8) {
                DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition] = 1;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 4
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_HOE);
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            if (!DAT_BuildingsState.isFarmTileReadyForWheatStageChange(farm)
                || DAT_BuildingsState.buildings[farm].farmerNextState
                    != OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                    = OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = OpenSHC::Map::Units::States::USWF_WALKING_TO_PLOUGH;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition, 0);
            DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                = DAT_BuildingsState.farmerDestinationTile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = DAT_BuildingsState.farmerDestinationTile;
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_SOWING) {
            // walking to the next tile to sow
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 257;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition] = 2;
            if (!DAT_BuildingsState.isFarmTileReadyForWheatStageChange(farm)
                || DAT_BuildingsState.buildings[farm].farmerNextState != OpenSHC::Map::Units::States::USWF_SOWING) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                    = OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition, 0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                = DAT_BuildingsState.farmerDestinationTile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = DAT_BuildingsState.farmerDestinationTile;
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_WALKING_TO_HARVEST) {
            // walking to the wheat to harvest
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].currentIndexInPathPlan
                    < DAT_UnitsState.units[DAT_CurrentUnitSlotID].totalSizeOfPathPlan
                // a ternary: the original picks the frame offset without a branch
                ? 385
                : 513;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = OpenSHC::Map::Units::States::USWF_HARVESTING;
            int const tile = DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition;
            DAT_UnitHasBecomeIdle = 0;
            DAT_DirectionAlgorithmState.calculateOrientation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y,
                tile
                    - DAT_ViewportRenderState
                        .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                        .addXgetTile,
                DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                DAT_DirectionAlgorithmState.orientation = 4;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
            DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_HARVEST);
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_HARVESTING) {
            // harvesting
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopFrame16 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .wheatFarmerHarvest[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 513;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 513
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 1
                && DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition]
                    < 120) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourcesGatheredCount++;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourcesGatheredCount >= 3) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourcesGatheredCount = 0;
                    DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition]
                        = 121;
                } else {
                    DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition]
                        = 120;
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            if (!DAT_BuildingsState.isFarmTileReadyForWheatStageChange(farm)
                || (DAT_BuildingsState.buildings[farm].farmerNextState
                        != OpenSHC::Map::Units::States::USWF_WALKING_TO_HARVEST
                    && DAT_BuildingsState.buildings[farm].farmerNextState
                        != OpenSHC::Map::Units::States::USWF_COLLECTING_SHEAF)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                    = OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = DAT_BuildingsState.buildings[farm].farmerNextState;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition, 0);
            DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                = DAT_BuildingsState.farmerDestinationTile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = DAT_BuildingsState.farmerDestinationTile;
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_COLLECTING_SHEAF) {
            // walking to the next tile to harvest
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition] = 120;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = OpenSHC::Map::Units::States::USWF_AWAITING_STORE_SPACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_AWAITING_STORE_SPACE) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 641;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 10) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_WHEAT, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (storage == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::PlayStockpileIsFullWarning();
            }
            if (DAT_BuildingsState.buildingIsAccessible(storage, 1) == 0) {
                return;
            }
            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[storage].buildingEntryX,
                    DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)storage;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = OpenSHC::Map::Units::States::USWF_TAKING_GOODS_TO_STORE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                = (short)OpenSHC::Map::Units::ComputeGoodsProduced(
                    DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_WHEAT_FARMER, FALSE);
            return;
        } else if (state == OpenSHC::Map::Units::States::USWF_TAKING_GOODS_TO_STORE) {
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 641;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker < 5) {
                return;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            if (DAT_BuildingsState.canBuildingStoreTheAmount(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    OpenSHC::Game::Resources::RT_WHEAT, 32)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_WHEAT, 1,
                    OpenSHC::Map::Units::STRC_STOCKPILE_WHEAT, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_WHEAT);
            } else {
                // the stockpile is full: look for another one
                int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                    OpenSHC::Game::Resources::RT_WHEAT, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = (short)storage;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                    if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                            DAT_BuildingsState.buildings[storage].buildingEntryX,
                            DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                    }
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                }
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit > 0) {
                return;
            }
            // read again, not `farm`: the original reloads the workplace after the calls
            int const workplace = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            if (!DAT_BuildingsState.isFarmTileReadyForWheatStageChange(workplace)
                || (DAT_BuildingsState.buildings[workplace].farmerNextState
                        != OpenSHC::Map::Units::States::USWF_WALKING_TO_HARVEST
                    && DAT_BuildingsState.buildings[workplace].farmerNextState
                        != OpenSHC::Map::Units::States::USWF_COLLECTING_SHEAF)) {
                OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                    = OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = DAT_BuildingsState.buildings[workplace].farmerNextState;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition, 0)) {
                DAT_UnitsState.changeDestinationByAmount(DAT_CurrentUnitSlotID, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                    = DAT_BuildingsState.farmerDestinationTile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile
                    = DAT_BuildingsState.farmerDestinationTile;
                return;
            }
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                = OpenSHC::Map::Units::States::USWF_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
            return;
        } else if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
            return;
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            return;
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1440;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitHasBecomeIdle = 1;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 1416;
        } else {
            if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1416;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    DAT_UnitHasBecomeIdle = 1;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 1392;
            } else {
                if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                    }
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].skipLossStatistic == 0) {
                            DAT_GameState.setLastEncounteredTroopUnit(
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner, DAT_CurrentUnitSlotID);
                        }
                    }
                    DAT_BuildingsState.buildings[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1]
                        .workerLossCountdown = OpenSHC::Map::Units::WPWL_COUNTDOWN_TICKS;
                    return;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.wheatFarmer
                    = OpenSHC::Map::Units::States::USWF_WAITING_FOR_FIELD_WORK;
                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                return;
            }
        }
        if (DAT_UnitHasBecomeIdle != 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        }
    }

}
}
