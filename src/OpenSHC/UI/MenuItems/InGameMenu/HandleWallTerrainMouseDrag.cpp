#include "../InGameMenu.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00437F00
        // FUNCTION: STRONGHOLDCRUSADER 0x00437CC0
        void InGameMenu::HandleWallTerrainMouseDrag()
        {
            if (!DAT_ViewportRenderState.viewportState.isMouseInViewport) {
                return;
            }
            if (DAT_TileMapState.flatViewToggleValue1) {
                DAT_ViewportRenderState.setupMouseTileXYFromFlatTile();
            } else {
                DAT_ViewportRenderState.setupMouseTileXY();
            }
            if (DAT_MouseState.leftClickStart) {
                DAT_TileMapState.dragStartX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragStartY = DAT_ViewportRenderState.viewportState.mouseTileY;
            } else if (!DAT_MouseState.draggingStopped && !DAT_MouseState.leftClickState) {
                if (DAT_ScrollingHandler.isScrolling_0x0) {
                    return;
                }
                DAT_TileMapState.dragStartX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragStartY = DAT_ViewportRenderState.viewportState.mouseTileY;
                DAT_TileMapState.dragEndX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragEndY = DAT_ViewportRenderState.viewportState.mouseTileY;
            } else {
                DAT_TileMapState.dragEndX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragEndY = DAT_ViewportRenderState.viewportState.mouseTileY;
            }
            if (!DAT_MouseState.draggingStopped) {
                int const tile = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.dragStartY].addXgetTile
                    + DAT_TileMapState.dragStartX;
                DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(DAT_TileMapState.dragStartX,
                    DAT_TileMapState.dragStartY, DAT_TileMapState.dragEndX, DAT_TileMapState.dragEndY);
                int orientation = DAT_DirectionAlgorithmState.orientation;
                if (orientation == 15) {
                    orientation = 0;
                }
                // The preview image turns with the map orientation.
                int image;
                switch (DAT_TileMapState.mapOrientation) {
                case 0:
                    image = GMFirstPictureIndex[5] + 908 + orientation * 8;
                    break;
                case 2:
                    image = GMFirstPictureIndex[5] + 908 + ((orientation - 2) & 7) * 8;
                    break;
                case 4:
                    image = GMFirstPictureIndex[5] + 908 + ((orientation - 4) & 7) * 8;
                    break;
                default:
                    image = GMFirstPictureIndex[5] + 908 + ((orientation + 2) & 7) * 8;
                    break;
                }
                if (DAT_MouseState.leftClickState) {
                    if (DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_RIVER) {
                        DAT_TileMapState.ConstructionGFXLayer[tile] = image;
                    }
                    DAT_TileMapState.buildingPlacementFail = FALSE;
                    return;
                }
                DAT_TileMapState.buildingPlacementFail = TRUE;
                DAT_TileMapState.renderPreviewMapperWithBrush(DAT_ViewportRenderState.viewportState.mouseTileX,
                    DAT_ViewportRenderState.viewportState.mouseTileY, DAT_TileMapState.currentMapperCommand);
                return;
            }
            int const tile = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.dragStartY].addXgetTile
                + DAT_TileMapState.dragStartX;
            if (DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_RIVER) {
                DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(DAT_TileMapState.dragStartX,
                    DAT_TileMapState.dragStartY, DAT_TileMapState.dragEndX, DAT_TileMapState.dragEndY);
                int orientation = DAT_DirectionAlgorithmState.orientation;
                if (orientation == 15) {
                    orientation = 0;
                }
                DAT_TileMapState.WallGFXLayer[tile] = orientation;
                DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TileMapState.dragStartX;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.dragStartY;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = 1;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_RIVER;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = 32;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
            }
        }

    }
}
}
