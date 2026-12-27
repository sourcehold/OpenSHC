#include "../TextureRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CEF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044ccc0
        void TextureRenderCore::resetMapSurfaceHeightRange()
        {
            this->mapGameSurfaceHeightRange.start = 0;
            this->mapGameSurfaceHeightRange.end = 2075;
        }

    } // namespace Drawing
} // namespace UI
} // namespace OpenSHC
