#include "../WindowAndDirectDraw.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

#ifdef OPENSHC_LOCALIZED
        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004682D0
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004682D0
        void WindowAndDirectDraw::releaseSurfaceDC(HDC dc, int mapGame)
        {
            if (mapGame != 0) {
                this->directDrawOffscreenSurfacePointer_mapGame->ReleaseDC(dc);
            } else {
                this->directDrawOffscreenSurfacePointer_screenMenu->ReleaseDC(dc);
            }
        }
#endif

    }
}
}
