#include "../TextureRenderCore.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CF60
        // FUNCTION: STRONGHOLDCRUSADER 0x0044cd30
        void TextureRenderCore::setScreenMenuSurfaceHeightRangeToResolution()
        {
            this->screenMenuSurfaceHeightRange.start = 0;
            this->screenMenuSurfaceHeightRange.end = DAT_WindowAndDirectDraw.resolutionY;
        }

    } // namespace Drawing
} // namespace UI
} // namespace OpenSHC
