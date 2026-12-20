#include "../Buildings.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x0041EDA0
    void Buildings::UpdateTower4()
    {
        DAT_GameState.addBuildingInRegistry(
            DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 2;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = 122;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage3 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage5 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage6 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage7 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointX
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x + 2;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointY
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y + 2;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress >= 40) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress = 0;
            DAT_BuildingsState.computeBuildingEntranceFlagsForOrientations(DAT_CurrentBuildingID);
        }
        if (DAT_BuildingsState.hasBuildingExitFlagForOrientation(DAT_CurrentBuildingID)
            != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 81;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
        }
        if (DAT_BuildingsState.hasBuildingEntranceFlagForOrientation(DAT_CurrentBuildingID)
            != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 90;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
        }
        int damage[8] = { 0 };
        int cracks = 9
            - DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentHealth * 9
                / DAT_BuildingsState.buildings[DAT_CurrentBuildingID].maxHealth;
        if (cracks > 8) {
            cracks = 8;
        }
        if (cracks != 0) {
            // The compiler turns this into a countdown with two running values (seed and seed >> 8)
            for (int i = 0; i < cracks; ++i) {
                damage[((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed >> 8)
                           + i)
                    & 7]
                    = ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed + i)
                          & 0xf)
                    + 1;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage5 = damage[0];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage6 = damage[1];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage7 = damage[2];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8 = damage[3];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = damage[4];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = damage[5];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = damage[6];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = damage[7];
        }
        int i = 0;
        if (DAT_BuildingsState.miscDisplayLayersRebuilt != 0) {
            // Mark the tiles listed for the current map orientation, clear the rest
            do {
                DAT_TileMapState.getBuildingSizeIndexMappingData(i, 6);
                int const tile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y
                              + DAT_TileMapState.buildingY]
                          .addXgetTile
                    + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x
                    + DAT_TileMapState.buildingX;
                // 0x10 is MD_BATCHED_SPRITES; MiscDisplay.hpp for its name moves UpdateCatapultBuilding, a later member
                // of this unit: 100% -> 99.6%
                DAT_TileMapState.MiscDisplayLayer[tile] &= ~0x10;
                for (int j = 0; j < 8; ++j) {
                    if (DAT_BuildingDefinedData
                            .Tower4And5BatchedSpriteTiles[DAT_TileMapState.mapOrientation / 2 * 8 + j]
                        == i) {
                        // 0x10 is MD_BATCHED_SPRITES; MiscDisplay.hpp for its name moves UpdateCatapultBuilding, a
                        // later member of this unit: 100% -> 99.6%
                        DAT_TileMapState.MiscDisplayLayer[tile] |= 0x10;
                        break;
                    }
                }
                ++i;
            } while (i < DAT_TileMapState.constructionTileCount);
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tileScanCountdown > 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tileScanCountdown -= 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tileScanCountdown == 0) {
                i = 0;
                BOOLEnum unitsOnTop = FALSE;
                do {
                    DAT_TileMapState.getBuildingSizeIndexMappingData(i, 6);
                    if (DAT_TileMapState
                            .UnitLayer[DAT_ViewportRenderState
                                           .translationMatrix[DAT_BuildingsState
                                                                  .buildings[DAT_CurrentBuildingID]
                                                                  .y
                                               + DAT_TileMapState.buildingY]
                                           .addXgetTile
                                + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x
                                + DAT_TileMapState.buildingX]
                        != 0) {
                        unitsOnTop = TRUE;
                        break;
                    }
                    ++i;
                } while (i < DAT_TileMapState.constructionTileCount);
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].hasUnitsOntop = unitsOnTop;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tileScanCountdown = 100;
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].hasUnitsOntop != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage3 = 123;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = 0;
        }
    }

}
}
