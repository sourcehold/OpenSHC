#include "../TextureRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CED0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044cca0
        void TextureRenderCore::setMapSurfaceHeightRange(int start, int end)
        {
            this->mapGameSurfaceHeightRange.start = start;
            this->mapGameSurfaceHeightRange.end = end;
        }
    }
}
}
