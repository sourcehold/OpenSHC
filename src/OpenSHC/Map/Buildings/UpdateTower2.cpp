#include "../Buildings.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041E880
    // FUNCTION: STRONGHOLDCRUSADER 0x0041E870
    void Buildings::UpdateTower2()
    {
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[buildingID].renderAnimation = 1;
        // assignment via a local stack pointer is required for a closer match
        int* displayOwnerFlagPtr = &DAT_BuildingsState.buildings[buildingID].displayOwnerFlag;
        *displayOwnerFlagPtr = 1;
        // through a pointer, like the flag above: the scheduler then keeps the x load below behind this store
        int* animationFramePtr = &DAT_BuildingsState.buildings[buildingID].animationFrame;
        *animationFramePtr = 0;
        short* someXPtr = &DAT_BuildingsState.buildings[buildingID].defensePointX;
        *someXPtr = DAT_BuildingsState.buildings[buildingID].x + 1;
        DAT_BuildingsState.buildings[buildingID].defensePointY = DAT_BuildingsState.buildings[buildingID].y + 1;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite1 = 1;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite2 = 0;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite3 = 0;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite4 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage1 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage5 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage6 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage7 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage8 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage9 = 0;
        DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage = 0;
        DAT_BuildingsState.buildings[buildingID].overlayImageID = 0;
        // assignment via a local stack pointer is required for a closer match
        int* extraOverlayImage10Ptr = &DAT_BuildingsState.buildings[buildingID].extraOverlayImage10;
        *extraOverlayImage10Ptr = 0;
        // assignment via a local stack pointer is required for a closer match
        int* buildingProgressPtr = &DAT_BuildingsState.buildings[buildingID].buildingProgress;
        *buildingProgressPtr += 1;
        if (*buildingProgressPtr >= 40) {
            DAT_BuildingsState.buildings[buildingID].buildingProgress = 0;
            DAT_BuildingsState.computeBuildingEntranceFlagsForOrientations(buildingID);
        }
        if (DAT_BuildingsState.hasBuildingExitFlagForOrientation(buildingID) != 0) {
            DAT_BuildingsState.buildings[buildingID].extraAnimationSprite2 = 81;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        }
        if (DAT_BuildingsState.hasBuildingEntranceFlagForOrientation(buildingID) != 0) {
            DAT_BuildingsState.buildings[buildingID].extraAnimationSprite4 = 90;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        }
        int damage[8] = { 0 };
        int cracks = 9
            - DAT_BuildingsState.buildings[buildingID].currentHealth * 9
                / DAT_BuildingsState.buildings[buildingID].maxHealth;
        if (cracks > 8) {
            cracks = 8;
        }
        if (cracks != 0) {
            for (int i = 0; i < cracks; ++i) {
                damage[((DAT_BuildingsState.buildings[buildingID].randomSeed >> 8) + i) & 7]
                    = ((DAT_BuildingsState.buildings[buildingID].randomSeed + i) & 0xf) + 1;
            }
            DAT_BuildingsState.buildings[buildingID].extraOverlayImage5 = damage[0];
            DAT_BuildingsState.buildings[buildingID].extraOverlayImage6 = damage[1];
            DAT_BuildingsState.buildings[buildingID].extraOverlayImage7 = damage[2];
            DAT_BuildingsState.buildings[buildingID].extraOverlayImage8 = damage[3];
            DAT_BuildingsState.buildings[buildingID].extraOverlayImage9 = damage[4];
            DAT_BuildingsState.buildings[buildingID].flagSlot.overlayImage = damage[5];
            DAT_BuildingsState.buildings[buildingID].overlayImageID = damage[6];
            DAT_BuildingsState.buildings[buildingID].extraOverlayImage10 = damage[7];
        }
        if (DAT_BuildingsState.miscDisplayLayersRebuilt == 0) {
            return;
        }
        // Mark the tiles listed for the current map orientation, clear the rest
        int i = 0;
        do {
            DAT_TileMapState.getBuildingSizeIndexMappingData(i, 4);
            int const tile = DAT_ViewportRenderState
                                 .translationMatrix[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y
                                     + DAT_TileMapState.buildingY]
                                 .addXgetTile
                + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x + DAT_TileMapState.buildingX;
            // 0x10 is MD_BATCHED_SPRITES; MiscDisplay.hpp for its name moves UpdateCatapultBuilding, a later member of
            // this unit: 100% -> 99.6%
            DAT_TileMapState.MiscDisplayLayer[tile] &= ~0x10;
            for (int j = 0; j < 4; ++j) {
                if (DAT_BuildingDefinedData.Tower2BatchedSpriteTiles[DAT_TileMapState.mapOrientation / 2 * 4 + j]
                    == i) {
                    // 0x10 is MD_BATCHED_SPRITES; MiscDisplay.hpp for its name moves UpdateCatapultBuilding, a later
                    // member of this unit: 100% -> 99.6%
                    DAT_TileMapState.MiscDisplayLayer[tile] |= 0x10;
                    break;
                }
            }
            ++i;
        } while (i < DAT_TileMapState.constructionTileCount);
    }

}
}
