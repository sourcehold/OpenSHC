#include "../InGameMenu.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00438110
        // FUNCTION: STRONGHOLDCRUSADER 0x00437ED0
        void InGameMenu::MenuItemActionHandler_InGameMenu_TriggerPlaceWallCommand()
        {
            if (DAT_GameSynchronyState.syncStatus != 0) {
                return;
            }
            if (DAT_GameSynchronyState.isSaveInProgress != 0) {
                return;
            }
            // only for the wall, wooden wall, stairs and crenel tools
            if (DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_WALL
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_WOODWALL
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_STAIR
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_CRENAL) {
                return;
            }
            if (!DAT_ViewportRenderState.viewportState.isMouseInViewport) {
                return;
            }
            DAT_MouseState.commandCursorOverlay = 1000;
            // the tile under the mouse
            if (DAT_TileMapState.flatViewToggleValue1) {
                DAT_ViewportRenderState.setupMouseTileXYFromFlatTile();
            } else {
                DAT_ViewportRenderState.setupMouseTileXY();
            }
            // a click starts the drag, a held button or a finished drag moves its end, no button puts both ends here
            if (DAT_MouseState.leftClickStart) {
                DAT_TileMapState.dragStartX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragStartY = DAT_ViewportRenderState.viewportState.mouseTileY;
            } else if (DAT_MouseState.draggingStopped || DAT_MouseState.leftClickState) {
                DAT_TileMapState.dragEndX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragEndY = DAT_ViewportRenderState.viewportState.mouseTileY;
            } else {
                if (DAT_ScrollingHandler.isScrolling_0x0) {
                    return;
                }
                DAT_TileMapState.dragStartX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragStartY = DAT_ViewportRenderState.viewportState.mouseTileY;
                DAT_TileMapState.dragEndX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.dragEndY = DAT_ViewportRenderState.viewportState.mouseTileY;
            }
            DAT_TileMapState.buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE;
            DAT_TileMapState.wallPlacementCost = 0;
            DAT_TileMapState.constructionTileCount = DAT_GameState.getWallTilesThatCanBeBuilt(
                DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Resources::RT_STONE);
            DAT_TileMapState.validateWallBuildPath(DAT_GameSynchronyState.currentPlayerSlotID,
                DAT_TileMapState.dragStartX, DAT_TileMapState.dragStartY, DAT_TileMapState.dragEndX,
                DAT_TileMapState.dragEndY, (ushort)DAT_TileMapState.currentMapperCommand);
            // until the drag stops, only the preview is drawn
            if (!DAT_MouseState.draggingStopped) {
                DAT_TileMapState.wallDragButtonUp = !DAT_MouseState.leftClickState;
                DAT_TileMapState.renderWallDragPreview(DAT_GameSynchronyState.currentPlayerSlotID,
                    DAT_TileMapState.dragStartX, DAT_TileMapState.dragStartY, DAT_TileMapState.dragEndX,
                    DAT_TileMapState.dragEndY, (ushort)DAT_TileMapState.currentMapperCommand);
                return;
            }
            if (DAT_TileMapState.illegalBuild) {
                // the panel feedback text with the fail reason's number
                if (DAT_TileMapState.buildingPlacementFailReason
                    != OpenSHC::Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE) {
                    DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(1,
                        OpenSHC::DE::SHCDE::TEXT_PANEL_FEEDBACK, DAT_TileMapState.buildingPlacementFailReason, 0, 100,
                        6000);
                }
                return;
            }
            DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TileMapState.dragStartX;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.dragStartY;
            DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.dragEndX;
            DAT_GameSynchronyState.DAT_GameCommandParam3 = DAT_TileMapState.dragEndY;
            DAT_GameSynchronyState.DAT_GameCommandParam4 = DAT_TileMapState.currentMapperCommand;
            DAT_GameSynchronyState.DAT_GameCommandParam5 = DAT_TileMapState.constructionTileCount;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_PLACE_WALL);
        }

    }
}
}
