#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GMImageSizes.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004554A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00455270
        void TextureRenderCore::transformTgxCompressedImageToRGB565(int imageIndex)
        {
            this->transformTgxFromRGB555ToRGB565(
                (ushort*)(this->gmProcessedImageData + DAT_GMImageOffsets[imageIndex]), DAT_GMImageSizes[imageIndex]);
        }

    }
}
}
