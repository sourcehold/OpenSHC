#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/Graphics/GmImageType.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004556D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004554A0
        void TextureRenderCore::drawTgxGmOnFlaggedSurface(GmID gmId, int imageIndexInGm, int xPos, int yPos)
        {
            // picture imageIndexInGm of the gm file, counted from 1
            int const imageIndex = GMFirstPictureIndex[gmId] + imageIndexInGm - 1;
            ushort* const source = (ushort*)(this->gmProcessedImageData + DAT_GMImageOffsets[imageIndex]);
            // interface elements and compressed images draw the same way
            // two tests as in the original (one test with ||: quick_diff 1.0000 -> 0.3014)
            if (this->gmFileHeaderColorpaletteArray[gmId].ImageType == OpenSHC::IO::Graphics::GIT_InterfaceElement) {
                this->drawTgxOnFlaggedSurface(xPos, yPos, DAT_GMImageHeaders.imh[imageIndex].width,
                    DAT_GMImageHeaders.imh[imageIndex].height, source);
            }
            if (this->gmFileHeaderColorpaletteArray[gmId].ImageType == OpenSHC::IO::Graphics::GIT_CompressedImage) {
                this->drawTgxOnFlaggedSurface(xPos, yPos, DAT_GMImageHeaders.imh[imageIndex].width,
                    DAT_GMImageHeaders.imh[imageIndex].height, source);
            }
        }

    }
}
}
