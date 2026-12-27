#include "../TextureRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CF00
        // FUNCTION: STRONGHOLDCRUSADER 0x0044CCD0
        void TextureRenderCore::saveMapSurfaceHeightRange()
        {
            this->savedMapSurfaceHeightRange_0x16c864.start = this->mapGameSurfaceHeightRange.start;
            this->savedMapSurfaceHeightRange_0x16c864.end = this->mapGameSurfaceHeightRange.end;
        }

    }
}
}
