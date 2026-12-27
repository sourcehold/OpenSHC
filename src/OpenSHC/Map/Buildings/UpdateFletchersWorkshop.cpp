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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00412D60
    // FUNCTION: STRONGHOLDCRUSADER 0x00412D50
    void Buildings::UpdateFletchersWorkshop()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        BOOLEnum animationDone = FALSE;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x1c2 = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        DAT_GameState.playerDataArray[owner].countFletchersPoleturners += 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        if (((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid + DAT_GameCore.mapTimeInTicks) & 0xff) == 0) {
            DAT_TileMapState.updateBuildingPlacementRotationPreview(
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation = DAT_TileMapState.uiBuildingRotation;
        }

        // Matching note: the bow and crossbow arms of state 0 share the frame store and the index check; the
        // original keeps the crossbow copy and the bow arm jumps into it.
        int shownFrame;
        // The animation tables are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].producedItemTypeNext
            == OpenSHC::Game::Resources::RT_BOW) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 8
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 58)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_FLETCH_LONG);
                }
                char frame;
                if (DAT_GameSynchronyState.currentGameMode != 0) {
                    frame = (char)DAT_BuildingDefinedData.FletcherWorkshopAnimationCycle
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                } else {
                    frame = (char)DAT_BuildingDefinedData.FletcherBowAnimationFramesSolitary
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                }
                if (frame <= 0) {
                    animationDone = TRUE;
                    goto checkIndex;
                }
                shownFrame = frame;
                goto storeFrame;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                if (DAT_GameSynchronyState.currentGameMode != 0) {
                    animationDone = TRUE;
                } else {
                    char const frame = DAT_BuildingDefinedData.FletchersWorkshopAnimationFrames1
                                           [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                    if (frame <= 0) {
                        animationDone = TRUE;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                    }
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex;
            }
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                char frame;
                if (DAT_GameSynchronyState.currentGameMode != 0) {
                    frame = (char)DAT_BuildingDefinedData.FletcherCrossbowAnimationFrames
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                } else {
                    frame = (char)DAT_BuildingDefinedData.FletcherCrossbowAnimationFramesSolitary
                                [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                }
                if (frame <= 0) {
                    animationDone = TRUE;
                    goto checkIndex;
                }
                shownFrame = frame + 36;
            // the bow branch shares this tail, as the original does; written out per branch: 42.8% -> 41.5%
            storeFrame:
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = shownFrame;
            checkIndex:
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 30) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                if (DAT_GameSynchronyState.currentGameMode != 0) {
                    animationDone = TRUE;
                } else {
                    char const frame = DAT_BuildingDefinedData.FletchersWorkshopAnimationFrames2
                                           [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                    if (frame <= 0) {
                        animationDone = TRUE;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 36;
                    }
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex;
            }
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

        int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (workerID != 0) {
            if (DAT_UnitsState.units[workerID].state.fletcher == OpenSHC::Map::Units::States::USF_PREPARING_TO_CRAFT) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else if (DAT_UnitsState.units[workerID].state.fletcher
                == OpenSHC::Map::Units::States::USF_CRAFTING_WEAPON) {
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
