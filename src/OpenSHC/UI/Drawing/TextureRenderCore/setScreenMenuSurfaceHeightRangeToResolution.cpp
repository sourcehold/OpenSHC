#include "OpenSHC/UI/Drawing/TextureRenderCore.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADER 0x0044cd30
        void TextureRenderCore::setScreenMenuSurfaceHeightRangeToResolution()
        {
            this->screenMenuSurfaceHeightRange.start = 0;
            this->screenMenuSurfaceHeightRange.end = DAT_WindowAndDirectDraw::ptr->resolutionY;
        }

    } // namespace Drawing
} // namespace UI
} // namespace OpenSHC
