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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00414730
    // FUNCTION: STRONGHOLDCRUSADER 0x00414720
    void Buildings::UpdateBakery()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        BOOLEnum animationDone = FALSE;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x1c2 = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        if (((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid + DAT_GameCore.mapTimeInTicks) & 0xff) == 0) {
            DAT_TileMapState.updateBuildingPlacementRotationPreview(
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation = DAT_TileMapState.uiBuildingRotation;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentlyNeededEmployeeCount == 0) {
            DAT_GameState.playerDataArray[owner].someCount13 += 1;
        }
        DAT_GameState.playerDataArray[owner].countBakers += 1;

        // BakeryAnimationFrames* are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 21
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 98
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 115
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 192
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 209
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 286
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 303
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 380) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BAKE2);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 35
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 129
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 223
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 317) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BAKE);
                }
            }
            char const frame
                = (char)DAT_BuildingDefinedData
                      .BakeryAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 15) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 2;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
            char const frame
                = (char)DAT_BuildingDefinedData
                      .BakeryAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex * 2;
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
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 31) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength < 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        }

        // Unit state 3 has no UnitState constant.
        int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (workerID != 0) {
            if (DAT_UnitsState.units[workerID].state.baker == OpenSHC::Map::Units::States::USB_STARTING_TO_BAKE) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else if (DAT_UnitsState.units[workerID].state.baker == OpenSHC::Map::Units::States::USB_BAKING_BREAD) {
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
        if (workerID == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 68;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 100) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 194) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 65;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 288) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 66;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 382) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 67;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 68;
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
