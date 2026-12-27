#include "../BuildingsState.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::IO::Graphics::GmID;
        using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040DC80
        // FUNCTION: STRONGHOLDCRUSADER 0x0040DC70
        void BuildingsState::createEntityForAssemblyPointsForActiveTabType()
        {
            // Shows the rally point flags and unit previews of the building whose menu is open
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM) {
                for (int i = 0; i < 7; ++i) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .barracksAssemblyPoints[i]
                            .x
                        == 0) {
                        continue;
                    }
                    int tile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .barracksAssemblyPoints[i]
                                   .x
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .barracksAssemblyPoints[i]
                                      .y]
                              .addXgetTile;
                    DAT_ViewportRenderState.createFloatingLayerElement(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                        (int)DAT_TileMapState.flagAnimationFrame % 10 + 97, 18, -1, tile, 0xa0022);
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        (GmID)DAT_BuildingDefinedData.BarracksAssemblyPointPreviewSprites[i][0],
                        DAT_BuildingDefinedData.BarracksAssemblyPointPreviewSprites[i][1],
                        DAT_BuildingDefinedData.BarracksAssemblyPointPreviewSprites[i][2] + 41,
                        DAT_BuildingDefinedData.BarracksAssemblyPointPreviewSprites[i][3] - 40, tile, 0xc0006);
                    if (i == 6) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            (GmID)DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[0],
                            DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[1],
                            DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[2] + 41,
                            DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[3] - 40, tile, 0xc0006);
                    }
                }
                return;
            }
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_MERCENARYPOST) {
                for (int i = 0; i < 7; ++i) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .mercenaryAssemblyPoints[i][0]
                        == 0) {
                        continue;
                    }
                    int tile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .mercenaryAssemblyPoints[i][0]
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .mercenaryAssemblyPoints[i][1]]
                              .addXgetTile;
                    DAT_ViewportRenderState.createFloatingLayerElement(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                        (int)DAT_TileMapState.flagAnimationFrame % 10 + 97, 18, -1, tile, 0xa0022);
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        (GmID)DAT_BuildingDefinedData.MercenaryAssemblyPointPreviewSprites[i][0],
                        DAT_BuildingDefinedData.MercenaryAssemblyPointPreviewSprites[i][1],
                        DAT_BuildingDefinedData.MercenaryAssemblyPointPreviewSprites[i][2] + 41,
                        DAT_BuildingDefinedData.MercenaryAssemblyPointPreviewSprites[i][3] - 40, tile, 0xc0006);
                    if (i == 1) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            (GmID)DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[0],
                            DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[1],
                            DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[2] + 41,
                            DAT_BuildingDefinedData.ExtraAssemblyPointPreviewSprite[3] - 40, tile, 0xc0006);
                    }
                }
                return;
            }
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_ENGINEERSGUILD) {
                for (int i = 0; i < 2; ++i) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .specialBuildingAssemblyPoints[i]
                            .x
                        == 0) {
                        continue;
                    }
                    int tile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                   .specialBuildingAssemblyPoints[i]
                                   .x
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .specialBuildingAssemblyPoints[i]
                                      .y]
                              .addXgetTile;
                    DAT_ViewportRenderState.createFloatingLayerElement(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                        (int)DAT_TileMapState.flagAnimationFrame % 10 + 97, 18, -1, tile, 0xa0022);
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        (GmID)DAT_BuildingDefinedData.EngineersGuildAssemblyPointPreviewSprites[i][0],
                        DAT_BuildingDefinedData.EngineersGuildAssemblyPointPreviewSprites[i][1],
                        DAT_BuildingDefinedData.EngineersGuildAssemblyPointPreviewSprites[i][2] + 41,
                        DAT_BuildingDefinedData.EngineersGuildAssemblyPointPreviewSprites[i][3] - 40, tile, 0xc0006);
                }
                return;
            }
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_TUNNELERSGUILD) {
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .specialBuildingAssemblyPoints[2]
                        .x
                    == 0) {
                    return;
                }
                int tile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                               .specialBuildingAssemblyPoints[2]
                               .x
                    + DAT_ViewportRenderState
                          .translationMatrix[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .specialBuildingAssemblyPoints[2]
                                  .y]
                          .addXgetTile;
                DAT_ViewportRenderState.createFloatingLayerElement(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                    (int)DAT_TileMapState.flagAnimationFrame % 10 + 97, 18, -1, tile, 0xa0022);
                DAT_ViewportRenderState.createFloatingLayerElement(
                    OpenSHC::IO::Graphics::GID_BODY_TUNNELOR, 3, 14, -40, tile, 0xc0006);
                return;
            }
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_CATHEDRAL) {
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .specialBuildingAssemblyPoints[3]
                        .x
                    == 0) {
                    return;
                }
                int tile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                               .specialBuildingAssemblyPoints[3]
                               .x
                    + DAT_ViewportRenderState
                          .translationMatrix[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .specialBuildingAssemblyPoints[3]
                                  .y]
                          .addXgetTile;
                DAT_ViewportRenderState.createFloatingLayerElement(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                    (int)DAT_TileMapState.flagAnimationFrame % 10 + 97, 18, -1, tile, 0xa0022);
                DAT_ViewportRenderState.createFloatingLayerElement(
                    OpenSHC::IO::Graphics::GID_BODY_FIGHTING_MONK, 3, 14, -40, tile, 0xc0006);
            }
        }

    }
}
}
