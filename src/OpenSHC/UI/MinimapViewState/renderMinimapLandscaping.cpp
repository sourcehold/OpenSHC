#include "../MinimapViewState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B75D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004B7460
    void MinimapViewState::renderMinimapLandscaping(int xPos, int yPos, int width, int height)
    {
        int const xOffset = (DAT_ViewportRenderState.viewportState.viewportHeight - 5) / 2
            + DAT_ViewportRenderState.viewportState.viewportX / 32;
        int const yOffset = DAT_ViewportRenderState.viewportState.viewportY / 8
            + DAT_ViewportRenderState.viewportState.viewportWidth / 2;
        if (this->needsRedraw != 0 || xOffset != this->lastRenderedXOffset || yOffset != this->lastRenderedYOffset) {
            if (200 < DAT_TileMapState.mapSize) {
                this->drawMinimap(xPos, yPos, width, height, 7, xOffset, yOffset, 2, 1, 0);
            } else {
                this->drawMinimap(xPos, yPos, width, height, 7, xOffset, yOffset, 4, 2, 0);
            }
        }
        this->blinkFrame = (this->blinkFrame + 1) % 4;
        this->lastRenderedXOffset = xOffset;
        this->lastRenderedYOffset = yOffset;
        this->needsRedraw = 0;
        this->field_0xc = 0;
    }

}
}
