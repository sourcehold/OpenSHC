#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // Active only while the worker is in unit state 2 (cmp word, 2 at 0x415AD8). The frame table is signed and only a
    // negative entry wraps (cmp byte, 0; jge at 0x415B26); updateBuildingGraphicsLayer gets the cached id (push edi).
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00415A90
    // FUNCTION: STRONGHOLDCRUSADER 0x00415A80
    void Buildings::UpdateApothecary()
    {
        int buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[buildingID].renderAnimation = 0;
        DAT_AICState.addBuildingToTargetableBuildings(buildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        buildingID = DAT_CurrentBuildingID;
        int workerID = DAT_BuildingsState.buildings[buildingID].workerID[0];
        if (workerID != 0
            && DAT_UnitsState.units[workerID].state.healer == OpenSHC::Map::Units::States::USHL_INSIDE_APOTHECARY) {
            DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 1;
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 1;
        } else {
            DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 0;
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 0;
            DAT_BuildingsState.buildings[buildingID].animationIndex = 0;
        }
        DAT_BuildingsState.updateVisuallyActiveState(buildingID);
        // assignment via a local stack pointer is required for 100% match
        short* incrementPtr = &DAT_BuildingsState.buildings[buildingID].animationIncrement;
        *incrementPtr = 1;
        if ((char)DAT_BuildingDefinedData
                .ApothecaryAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex]
            < 0) {
            // assignment via a local stack pointer is required for 100% match
            short* indexPtr = &DAT_BuildingsState.buildings[buildingID].animationIndex;
            *indexPtr = 0;
            DAT_BuildingsState.buildings[buildingID].animationCycleCount += 1;
            DAT_BuildingsState.buildings[buildingID].animationCycleCompleted = 1;
        } else {
            DAT_BuildingsState.buildings[buildingID].animationCycleCompleted = 0;
        }
        // assignment via a local stack pointer is required for 100% match
        int* framePtr = &DAT_BuildingsState.buildings[buildingID].animationFrame;
        *framePtr = (char)DAT_BuildingDefinedData
                        .ApothecaryAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
        if (DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[buildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(buildingID);
            buildingID = DAT_CurrentBuildingID;
            DAT_BuildingsState.buildings[buildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive;
        }
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
            // assignment via a local stack pointer is required for 100% match
            int* showOverlaysPtr = &DAT_BuildingsState.buildings[buildingID].displayOwnerFlag;
            *showOverlaysPtr = 1;
            DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage += 1;
            if ((char)DAT_BuildingDefinedData
                    .SharedOverlayAnimationFrames[DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[buildingID].overlayImageID
                = (char)DAT_BuildingDefinedData
                      .SharedOverlayAnimationFrames[DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage / 2];
            return;
        }
        DAT_BuildingsState.buildings[buildingID].overlayImageID = 0;
    }

}
}
