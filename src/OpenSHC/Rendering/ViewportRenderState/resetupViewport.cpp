#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Rendering/Enums/ViewportConstants.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
    using OpenSHC::UI::Enums::MenuViewType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E7B00
    // FUNCTION: STRONGHOLDCRUSADER 0x004E7770
    void ViewportRenderState::resetupViewport(int zoomUnk)
    {
        int savedViewportY = this->viewportState.viewportY
            + this->viewportState.screenCenterRowOffset * Enums::VC_TILE_ROW_PIXEL_HEIGHT;
        int savedViewportX
            = this->viewportState.screenCenterColumnOffset * Enums::VC_TILE_PIXEL_WIDTH + this->viewportState.viewportX;
        this->viewportState.isZoomedOut = zoomUnk;

        if ((DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU
                || DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAP_EDITOR_LANDSCAPING)
            && (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
            this->setupViewport(0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY);
        } else {
            this->setupViewport(0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY - 128);
        }
        this->viewportState.viewportX
            = savedViewportX - this->viewportState.screenCenterColumnOffset * Enums::VC_TILE_PIXEL_WIDTH;
        this->viewportState.viewportY
            = savedViewportY - this->viewportState.screenCenterRowOffset * Enums::VC_TILE_ROW_PIXEL_HEIGHT;
        this->setViewportBasedOnMapSize();
    }

}
}
