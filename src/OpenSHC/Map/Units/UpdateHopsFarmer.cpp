#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005533A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00552F80
    void Units::UpdateHopsFarmer()
    {
        int const farm = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeSpecificRestingState
            = OpenSHC::Map::Units::States::USHF_WAITING_FOR_FIELD_WORK;
        OpenSHC::Map::Units::States::UnitState_HopsFarmerShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer;
        if (state == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown--;
                if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
                }
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].goToRallyPoint = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
            }
        } else if (state == OpenSHC::Map::Units::States::USHF_WAITING_FOR_FIELD_WORK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hopsFarmerIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .hopsFarmerIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 769;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 768;
            }
            if (OpenSHC::Map::Units::SetStateToFreetimeWalking(DAT_CurrentUnitSlotID, DAT_UnitHasBecomeIdle, 0)
                || DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (!DAT_BuildingsState.setNewOnFarmDestination(farm)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                = DAT_BuildingsState.buildings[farm].farmerNextState;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition
                        + DAT_BuildingsState.hopFarmerDestinationOffsetX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                        + DAT_BuildingsState.hopFarmerDestinationOffsetY,
                    0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_WAITING_FOR_FIELD_WORK;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                = DAT_BuildingsState.farmerDestinationTile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = DAT_BuildingsState.farmerDestinationTile;
        } else if (state == OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE) {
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
            if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_WAITING_FOR_FIELD_WORK;
            }
        } else if (state == OpenSHC::Map::Units::States::USHF_WALKING_TO_PLANT) {
            // walking to a field to plant
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer = OpenSHC::Map::Units::States::USHF_PLANTING;
            DAT_DirectionAlgorithmState.calculateOrientationFromTiles(DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                DAT_DirectionAlgorithmState.orientation = 4;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
        } else if (state == OpenSHC::Map::Units::States::USHF_PLANTING) {
            // planting
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopFrame16 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hopsFarmerPlant[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 848;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 845
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile] = 2;
            if (DAT_BuildingsState.setNewOnFarmDestination(farm)
                && DAT_BuildingsState.buildings[farm].farmerNextState
                    == OpenSHC::Map::Units::States::USHF_WALKING_TO_PLANT) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                    = DAT_ViewportRenderState
                          .tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition
                    = DAT_BuildingsState.farmerDestinationTile
                    - DAT_ViewportRenderState
                          .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                          .addXgetTile;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition
                        + DAT_BuildingsState.hopFarmerDestinationOffsetX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                        + DAT_BuildingsState.hopFarmerDestinationOffsetY,
                    0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                    = DAT_BuildingsState.farmerDestinationTile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile
                    = DAT_BuildingsState.farmerDestinationTile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_WALKING_TO_PLANT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit = 0;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                = OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED_NO_BREAK;
        } else if (state == OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST) {
            // walking to a field to harvest
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitHasBecomeIdle = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer = OpenSHC::Map::Units::States::USHF_HARVESTING;
            DAT_DirectionAlgorithmState.calculateOrientationFromTiles(DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                DAT_DirectionAlgorithmState.orientation = 4;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
        } else if (state == OpenSHC::Map::Units::States::USHF_HARVESTING) {
            // harvesting
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].faceViewer = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopFrame16 = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .hopsFarmerHarvest[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 784;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 780
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit++;
            DAT_TileMapState.DamageLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile] = 80;
            OpenSHC::WindowsHelper::Enums::BOOLEnum const found = DAT_BuildingsState.setNewOnFarmDestination(farm);
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                >= OpenSHC::Map::Units::HVW_HOPS_PER_TRIP) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_AWAITING_STORE_SPACE;
                return;
            }
            if (!found
                || DAT_BuildingsState.buildings[farm].farmerNextState
                    != OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                = OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition
                    + DAT_BuildingsState.hopFarmerDestinationOffsetX,
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                    + DAT_BuildingsState.hopFarmerDestinationOffsetY,
                0);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                = DAT_BuildingsState.farmerDestinationTile;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile = DAT_BuildingsState.farmerDestinationTile;
        } else if (state == OpenSHC::Map::Units::States::USHF_AWAITING_STORE_SPACE) {
            // waiting with the harvest
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 913;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].idleActivityType = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 10) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                OpenSHC::Game::Resources::RT_HOPS, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
            if (storage == 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Map::Units::PlayStockpileIsFullWarning();
            }
            if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0
                && DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[storage].buildingEntryX,
                    DAT_BuildingsState.buildings[storage].buildingEntryY, 0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID = DAT_BuildingsState.buildings[storage].uid;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_TAKING_GOODS_TO_STORE;
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                        = OpenSHC::Map::Units::ComputeGoodsProduced(
                            DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_HOPS_FARMER, TRUE);
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit
                        = OpenSHC::Map::Units::ComputeGoodsProduced(
                            DAT_CurrentUnitSlotID, OpenSHC::Map::Units::GPPC_HOPS_FARMER_SOLITARY, TRUE);
                }
            }
        } else if (state == OpenSHC::Map::Units::States::USHF_TAKING_GOODS_TO_STORE) {
            // carrying hops to the stockpile
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, FALSE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 913;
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
                    OpenSHC::Game::Resources::RT_HOPS, 16)
                != 0) {
                DAT_BuildingsState.addResourceToStockpile(
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetUID, OpenSHC::Game::Resources::RT_HOPS, 1,
                    OpenSHC::Map::Units::STRC_STOCKPILE_HOPS, 1);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].resourceToDeposit--;
                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_STOCK_HOPS);
            } else {
                int const storage = DAT_BuildingsState.getBuildingThatCanStoreThisResource(
                    OpenSHC::Game::Resources::RT_HOPS, 1, DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner);
                if (DAT_BuildingsState.buildingIsAccessible(storage, 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetID_OR_targetBuildingID = storage;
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
            // read again: the original reloads workplaceBuildingID_1 after the calls (reusing farm: 0.9272)
            int const ownFarm = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            if (!DAT_BuildingsState.setNewOnFarmDestination(ownFarm)
                || DAT_BuildingsState.buildings[ownFarm].farmerNextState
                    != OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST) {
                OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                    = OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                    = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                = OpenSHC::Map::Units::States::USHF_WALKING_TO_HARVEST;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_BuildingsState.farmerDestinationTile];
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition = DAT_BuildingsState.farmerDestinationTile
                - DAT_ViewportRenderState
                      .translationMatrix[DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition]
                      .addXgetTile;
            if (DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationXPosition
                        + DAT_BuildingsState.hopFarmerDestinationOffsetX,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationYPosition
                        + DAT_BuildingsState.hopFarmerDestinationOffsetY,
                    0)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationTilePosition
                    = DAT_BuildingsState.farmerDestinationTile;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedBuildingTile
                    = DAT_BuildingsState.farmerDestinationTile;
                return;
            }
            OpenSHC::Map::Units::IncrementWorkTimerAndOptionallyUpdateAverage(DAT_CurrentUnitSlotID, TRUE);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                = OpenSHC::Map::Units::States::USHF_GOING_TO_WORKPLACE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].destinationNeeded
                = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
        } else if (state == OpenSHC::Map::Units::States::US_TAKING_A_BREAK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            OpenSHC::Map::Units::SetRestingForUnit(DAT_CurrentUnitSlotID);
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1440;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 1416;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Long[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1416;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 1392;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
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
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.hopsFarmer
                = OpenSHC::Map::Units::States::USHF_WAITING_FOR_FIELD_WORK;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
