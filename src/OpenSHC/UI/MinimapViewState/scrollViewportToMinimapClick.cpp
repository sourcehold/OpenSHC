#include "../MinimapViewState.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B5280
    // FUNCTION: STRONGHOLDCRUSADER 0x004B5110
    void MinimapViewState::scrollViewportToMinimapClick()
    {
        if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU
            && (DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_SOLDIERS
                || DAT_TileMapState.unitSelectionMode == 1)
            && !DAT_MouseState.rightClickState) {
            return;
        }
        // the original computes the Y offset before X
        int const mouseY = DAT_MouseState.screenSpaceY - this->y;
        DAT_ViewportRenderState.viewportState.viewportX
            = ((DAT_MouseState.screenSpaceX - this->x) / this->widthFactor * this->oneOrTwo
                  - (DAT_ViewportRenderState.viewportState.viewportHeight - 5) / 2 + this->tileOffsetX)
            * 32;
        DAT_ViewportRenderState.viewportState.viewportY
            = (mouseY / this->heightFactor * this->oneOrTwo - DAT_ViewportRenderState.viewportState.viewportWidth / 2
                  + this->tileOffsetY)
            * 8;
        DAT_ViewportRenderState.setViewportBasedOnMapSize();
    }

}
}
