#include "../WindowAndDirectDraw.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

#ifdef OPENSHC_LOCALIZED
        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00468290
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00468290
        HDC WindowAndDirectDraw::getSurfaceDC(int mapGame)
        {
            HDC dc;
            if (mapGame != 0) {
                this->directDrawOffscreenSurfacePointer_mapGame->GetDC(&dc);
            } else {
                this->directDrawOffscreenSurfacePointer_screenMenu->GetDC(&dc);
            }
            return dc;
        }
#endif

    }
}
}
