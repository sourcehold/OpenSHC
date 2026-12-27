#include "../TextureRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CF20
        // FUNCTION: STRONGHOLDCRUSADER 0x0044CCF0
        void TextureRenderCore::restoreMapSurfaceHeightRange()
        {
            this->mapGameSurfaceHeightRange.start = this->savedMapSurfaceHeightRange_0x16c864.start;
            this->mapGameSurfaceHeightRange.end = this->savedMapSurfaceHeightRange_0x16c864.end;
        }

    }
}
}
