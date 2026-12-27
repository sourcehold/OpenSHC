#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GMImageSizes.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004554C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00455290
        void TextureRenderCore::transformTilesetToRGB565(int imageIndex)
        {
            // A tile object is a 512-byte tile, followed by TGX data when its direction is set
            this->transformTileObjectToRGB565(DAT_GMImageOffsets[imageIndex]);
            if (DAT_GMImageHeaders.imh[imageIndex].direction != 0) {
                this->transformTgxFromRGB555ToRGB565(
                    (ushort*)(this->gmProcessedImageData + DAT_GMImageOffsets[imageIndex] + 512),
                    DAT_GMImageSizes[imageIndex] - 512);
            }
        }

    }
}
}
