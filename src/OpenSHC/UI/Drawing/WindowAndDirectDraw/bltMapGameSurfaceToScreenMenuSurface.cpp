#include "../WindowAndDirectDraw.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004708C0
        // FUNCTION: STRONGHOLDCRUSADER 0x004706A0
        void WindowAndDirectDraw::bltMapGameSurfaceToScreenMenuSurface(RECT sourceRect, RECT destinationRect)
        {
            this->clipBltRectsToScreenInWindowedMode(&destinationRect, &sourceRect);
            this->directDrawOffscreenSurfacePointer_screenMenu->Blt(
                &destinationRect, this->directDrawOffscreenSurfacePointer_mapGame, &sourceRect, DDBLT_WAIT, NULL);
        }

    }
}
}
