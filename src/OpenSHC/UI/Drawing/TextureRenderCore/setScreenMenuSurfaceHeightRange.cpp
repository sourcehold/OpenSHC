#include "../TextureRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CF40
        // FUNCTION: STRONGHOLDCRUSADER 0x0044cd10
        void TextureRenderCore::setScreenMenuSurfaceHeightRange(int start, int end)
        {
            this->screenMenuSurfaceHeightRange.start = start;
            this->screenMenuSurfaceHeightRange.end = end;
        }

    }
}
}
