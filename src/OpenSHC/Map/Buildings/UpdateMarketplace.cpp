#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00415CA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00415C90
    void Buildings::UpdateMarketplace()
    {
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[buildingID].animationIncrement = 1;
        DAT_BuildingsState.buildings[buildingID].displayOwnerFlag = 0;
        if (DAT_GameCore.gameMode_2 == Game::GM_SKIRMISH_AND_MULTIPLAYER) {
            DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 1;
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 1;
        } else if (DAT_GameState.mapAndTime.traderState == 2) {
            // assignment via a local stack pointer is required for 100% match
            short* renderAnimationPtr = &DAT_BuildingsState.buildings[buildingID].renderAnimation;
            *renderAnimationPtr = 1;
            if (DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive != 1) {
                DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 1;
                DAT_BuildingsState.buildings[buildingID].animationFrame = 0;
                DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 31;
                DAT_BuildingsState.buildings[buildingID].animationCycleCount = 0;
            }
        } else {
            if (DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive == 1) {
                DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 0;
                DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 1;
            }
            if (DAT_BuildingsState.buildings[buildingID].renderBlendStrength != 0
                && DAT_BuildingsState.buildings[buildingID].renderBlendStrength < 32) {
                DAT_BuildingsState.buildings[buildingID].renderAnimation = 1;
            }
        }
        DAT_BuildingsState.updateVisuallyActiveState(buildingID);
        if (DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[buildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(buildingID);
            buildingID = DAT_CurrentBuildingID;
            DAT_BuildingsState.buildings[buildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive;
        }
        DAT_BuildingsState.buildings[buildingID].animationFrame
            = (char)DAT_BuildingDefinedData.AnimMarketPlace[DAT_BuildingsState.buildings[buildingID].animationIndex];
        if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 0) {
            // assignment via a local stack pointer is required for a closer match
            short* animationIndexPtr = &DAT_BuildingsState.buildings[buildingID].animationIndex;
            *animationIndexPtr = 0;
            DAT_BuildingsState.buildings[buildingID].animationCycleCount += 1;
            DAT_BuildingsState.buildings[buildingID].animationCycleCompleted = 1;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        } else {
            DAT_BuildingsState.buildings[buildingID].animationCycleCompleted = 0;
        }
        if (DAT_BuildingsState.buildings[buildingID].renderBlendStrength > 0) {
            if (DAT_BuildingsState.buildings[buildingID].animationCycleCount == 0) {
                DAT_BuildingsState.buildings[buildingID].renderBlendStrength -= 1;
            } else {
                DAT_BuildingsState.buildings[buildingID].renderBlendStrength += 1;
            }
        }
        if (DAT_BuildingsState.buildings[buildingID].renderBlendStrength <= 0) {
            DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
        }
        if (DAT_BuildingsState.buildings[buildingID].renderBlendStrength >= 32) {
            DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 32;
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 0;
        }
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            // assignment via a local stack pointer is required for a closer match
            int* displayOwnerFlagPtr = &DAT_BuildingsState.buildings[buildingID].displayOwnerFlag;
            *displayOwnerFlagPtr = 1;
            DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage += 1;
            if (DAT_BuildingDefinedData
                    .SharedOverlayAnimationFrames[DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[buildingID].overlayImageID
                = DAT_BuildingDefinedData
                      .SharedOverlayAnimationFrames[DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage / 2];
        } else {
            DAT_BuildingsState.buildings[buildingID].overlayImageID = 0;
        }
    }

}
}
