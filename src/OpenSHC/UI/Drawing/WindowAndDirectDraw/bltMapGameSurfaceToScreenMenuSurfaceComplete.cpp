#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00470830
        // FUNCTION: STRONGHOLDCRUSADER 0x00470610
        void WindowAndDirectDraw::bltMapGameSurfaceToScreenMenuSurfaceComplete()
        {
            RECT sourceRect;
            RECT destinationRect;
            sourceRect.left = DAT_ViewportRenderState.viewportState.currentCameraOffsetX;
            sourceRect.top = DAT_ViewportRenderState.viewportState.currentCameraOffsetY;
            // The original reads these fields through the global instance, not through this.
            sourceRect.right
                = DAT_ViewportRenderState.viewportState.currentCameraOffsetX + DAT_WindowAndDirectDraw.resolutionX;
            // 128 is the height of the bottom panel
            sourceRect.bottom = DAT_WindowAndDirectDraw.resolutionY - 128
                + DAT_ViewportRenderState.viewportState.currentCameraOffsetY;
            destinationRect.bottom = DAT_WindowAndDirectDraw.resolutionY - 128;
            destinationRect.right = DAT_WindowAndDirectDraw.resolutionX;
            destinationRect.left = 0;
            destinationRect.top = 0;
            this->clipBltRectsToScreenInWindowedMode(&destinationRect, &sourceRect);
            this->directDrawOffscreenSurfacePointer_screenMenu->Blt(
                &destinationRect, this->directDrawOffscreenSurfacePointer_mapGame, &sourceRect, DDBLT_WAIT, NULL);
        }

    }
}
}
