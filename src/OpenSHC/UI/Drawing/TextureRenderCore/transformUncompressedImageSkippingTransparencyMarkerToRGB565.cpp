#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GMImageSizes.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455480
        // FUNCTION: STRONGHOLDCRUSADER 0x00455250
        void TextureRenderCore::transformUncompressedImageSkippingTransparencyMarkerToRGB565(int imageIndex)
        {
            this->transformRawFromRGB555To565SkippingTransparencyMarker(
                DAT_GMImageOffsets[imageIndex], DAT_GMImageSizes[imageIndex]);
        }

    }
}
}
