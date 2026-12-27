#include "../MinimapViewState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B7470
    // FUNCTION: STRONGHOLDCRUSADER 0x004B7300
    void MinimapViewState::renderMinimapMain()
    {
        int const xOffset = (DAT_ViewportRenderState.viewportState.viewportHeight - 5) / 2
            + DAT_ViewportRenderState.viewportState.viewportX / 32;
        int const yOffset = DAT_ViewportRenderState.viewportState.viewportY / 8
            + DAT_ViewportRenderState.viewportState.viewportWidth / 2;
        if (this->needsRedraw || xOffset != this->lastRenderedXOffset || yOffset != this->lastRenderedYOffset) {
            if (DAT_TileMapState.mapSize > OpenSHC::Map::MC_MAP_SIZE_200) {
                this->drawMinimap(
                    DAT_MenuHandlerState.x + 571, DAT_MenuHandlerState.y + 465, 126, 126, 7, xOffset, yOffset, 2, 1, 0);
            } else {
                this->drawMinimap(
                    DAT_MenuHandlerState.x + 571, DAT_MenuHandlerState.y + 465, 126, 126, 7, xOffset, yOffset, 4, 2, 0);
            }
        }
        this->lastRenderedXOffset = xOffset;
        this->lastRenderedYOffset = yOffset;
        this->needsRedraw = FALSE;
        this->field_0xc = 0;
        this->blinkFrame = (this->blinkFrame + 1) % 4;
        if (DAT_TileMapState.DAT_SelectionIconType != 0 && this->minimapClickEnabled
            && DAT_MouseState.screenSpaceX >= DAT_MenuHandlerState.x + 571
            && DAT_MouseState.screenSpaceX < DAT_MenuHandlerState.x + 697
            && DAT_MouseState.screenSpaceY >= DAT_MenuHandlerState.y + 465
            && DAT_MouseState.screenSpaceY < DAT_MenuHandlerState.y + 591) {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_MINI_CURSORS,
                DAT_TileMapState.DAT_SelectionIconType,
                DAT_MouseState.screenSpaceX
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[OpenSHC::DE::SHCDE::GM_MINI_CURSORS]
                        .originX,
                DAT_MouseState.screenSpaceY
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[OpenSHC::DE::SHCDE::GM_MINI_CURSORS]
                        .originY);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }
    }

}
}
