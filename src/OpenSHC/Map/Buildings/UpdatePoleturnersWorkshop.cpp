#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004138E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004138D0
    void Buildings::UpdatePoleturnersWorkshop()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        BOOLEnum animationDone = FALSE;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x1c2 = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        DAT_GameState.playerDataArray[owner].countFletchersPoleturners += 1;
        if (((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid + DAT_GameCore.mapTimeInTicks) & 0xff) == 0) {
            DAT_TileMapState.updateBuildingPlacementRotationPreview(
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation = DAT_TileMapState.uiBuildingRotation;
        }

        // The animation tables are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].producedItemTypeNext
            == OpenSHC::Game::Resources::RT_SPEAR) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 7
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 39
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 74
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 106
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 140
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 175)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_POLE_TURN);
                }
                char frame;
                if (DAT_GameSynchronyState.currentGameMode == 0) {
                    frame = (char)DAT_BuildingDefinedData.PoleturnersWorkshopAnimationFrames4Solitary
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                } else {
                    frame = (char)DAT_BuildingDefinedData.PoleturnersWorkshopAnimationFrames4
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                }
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 94;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 30) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                char const frame = (char)DAT_BuildingDefinedData.PoleturnersWorkshopAnimationFrames5
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 94;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex;
            }
            if (animationDone) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
                }
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].producedItemTypeNext
            == OpenSHC::Game::Resources::RT_PIKE) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                char const frame = (char)DAT_BuildingDefinedData.PoleturnersWorkshopAnimationFrames1
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 30) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame == 61) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength += 1;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1
                || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 2
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 48)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_POLE_GRIND);
                }
                char frame;
                if (DAT_GameSynchronyState.currentGameMode == 0) {
                    frame = (char)DAT_BuildingDefinedData.PoleturnersWorkshopAnimationFrames2Solitary
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                } else {
                    frame = (char)DAT_BuildingDefinedData.PoleturnersWorkshopAnimationFrames2
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                }
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 61;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 32) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                char const frame = DAT_BuildingDefinedData.PoleturnersWorkshopAnimationFrames3
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 61;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex;
            }
            if (animationDone) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 3;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
                }
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 31) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength < 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        }

        int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (workerID != 0) {
            if (DAT_UnitsState.units[workerID].state.poleTurner == OpenSHC::Map::Units::States::USPT_LOADING_WOOD) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else if (DAT_UnitsState.units[workerID].state.poleTurner
                == OpenSHC::Map::Units::States::USPT_TURNING_POLE) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        }
        DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage += 1;
            if (DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID
                = DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2];
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        }
    }

}
}
