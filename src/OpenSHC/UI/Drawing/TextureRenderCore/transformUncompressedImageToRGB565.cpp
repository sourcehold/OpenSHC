#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GMImageSizes.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455510
        // FUNCTION: STRONGHOLDCRUSADER 0x004552e0
        void TextureRenderCore::transformUncompressedImageToRGB565(int imageIndex)
        {
            this->transformRawFromRGB555To565(DAT_GMImageOffsets[imageIndex], DAT_GMImageSizes[imageIndex]);
        }

    }
}
}
