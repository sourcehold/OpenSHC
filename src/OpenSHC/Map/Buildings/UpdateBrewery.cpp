#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00414B70
    // FUNCTION: STRONGHOLDCRUSADER 0x00414B60
    void Buildings::UpdateBrewery()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x1c2 = 1;
        int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (workerID != 0) {
            if (DAT_UnitsState.units[workerID].state.brewer == OpenSHC::Map::Units::States::USBR_LOADING_HOPS) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else if (DAT_UnitsState.units[workerID].state.brewer == OpenSHC::Map::Units::States::USBR_BREWING_ALE) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentlyNeededEmployeeCount == 0) {
            DAT_GameState.playerDataArray[owner].someCount12 += 1;
        }
        DAT_GameState.playerDataArray[owner].countBrewers += 1;
        int const visuallyActive = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }

        BOOLEnum animationDone = FALSE;
        if (visuallyActive == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        if (((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid + DAT_GameCore.mapTimeInTicks) & 0xff) == 0) {
            DAT_TileMapState.updateBuildingPlacementRotationPreview(
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation = DAT_TileMapState.uiBuildingRotation;
        }

        // BreweryAnimationFrames1..3 are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 5
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 52
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 100
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 150
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 200
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 250
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 300
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 350
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 400)) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_STIR);
            }
            char const frame
                = (char)DAT_BuildingDefinedData
                      .BreweryAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
            char const frame
                = DAT_BuildingDefinedData
                      .BreweryAnimationFrames4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 16;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 5)) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_STIR);
            }
            char const frame
                = (char)DAT_BuildingDefinedData
                      .BreweryAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
            char const frame
                = DAT_BuildingDefinedData
                      .BreweryAnimationFrames4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 16;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 5)) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_STIR);
            }
            char const frame
                = (char)DAT_BuildingDefinedData
                      .BreweryAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
            char const frame
                = DAT_BuildingDefinedData
                      .BreweryAnimationFrames4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 16;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
            char const frame
                = DAT_BuildingDefinedData
                      .BreweryAnimationFrames5[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 32;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 5)) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_STIR);
            }
            char const frame
                = (char)DAT_BuildingDefinedData
                      .BreweryAnimationFrames3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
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
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 4;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 5;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 6;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 7;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state
                    = DAT_GameSynchronyState.currentGameMode != 0 ? 4 : 0;
            }
        }

        if (visuallyActive == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
            }
            if (DAT_BuildingDefinedData
                    .BreweryAnimationFrames6[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                = DAT_BuildingDefinedData
                      .BreweryAnimationFrames6[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame]
                + 48;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
            }
            if (DAT_BuildingDefinedData.SecondaryOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                = DAT_BuildingDefinedData.SecondaryOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                + 16;
        }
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
