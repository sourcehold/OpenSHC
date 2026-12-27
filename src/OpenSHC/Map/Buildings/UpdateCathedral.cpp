#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00417890
    // FUNCTION: STRONGHOLDCRUSADER 0x004177E0
    void Buildings::UpdateCathedral()
    {
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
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
        if (DAT_GameCore.gameMode_2 != 0 || DAT_GameCore.missionNumber1to20 != 7) {
            return;
        }
        if (DAT_BuildingsState.buildings[buildingID].currentHealth
            <= DAT_BuildingsState.buildings[buildingID].maxHealth * 3 / 10) {
            if (DAT_BuildingsState.buildings[buildingID].damagedSpriteShown == 0
                || DAT_BuildingsState.buildings[buildingID].spriteID != 287) {
                DAT_BuildingsState.buildings[buildingID].damagedSpriteShown = 1;
                DAT_BuildingsState.buildings[buildingID].spriteID = 287;
                DAT_TileMapState.updateBuildingGraphicsLayer(buildingID);
            }
        } else {
            DAT_BuildingsState.buildings[buildingID].damagedSpriteShown = 0;
        }
    }

}
}
