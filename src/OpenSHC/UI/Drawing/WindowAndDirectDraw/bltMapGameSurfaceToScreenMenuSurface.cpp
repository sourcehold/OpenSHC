#include "../WindowAndDirectDraw.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADER 0x004706A0
        void WindowAndDirectDraw::bltMapGameSurfaceToScreenMenuSurface(RECT sourceRect, RECT destinationRect)
        {
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                &destinationRect, &sourceRect);
            this->directDrawOffscreenSurfacePointer_screenMenu->Blt(
                &destinationRect, this->directDrawOffscreenSurfacePointer_mapGame, &sourceRect, DDBLT_WAIT, NULL);
        }

    }
}
}
