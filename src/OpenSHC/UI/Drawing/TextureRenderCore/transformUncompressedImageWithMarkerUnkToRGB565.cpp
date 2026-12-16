#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GMImageSizes.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADER 0x00455250
        void TextureRenderCore::transformUncompressedImageWithMarkerUnkToRGB565(int imageIndex)
        {
            this->transformRawWithMarkerUnkToRGB555To565(DAT_GMImageOffsets[imageIndex], DAT_GMImageSizes[imageIndex]);
        }

    }
}
}
