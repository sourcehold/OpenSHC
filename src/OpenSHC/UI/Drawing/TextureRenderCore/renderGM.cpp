#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/Graphics/GmImageType.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455530
        // FUNCTION: STRONGHOLDCRUSADER 0x00455300
        void TextureRenderCore::renderGM(eGM gmID, int imageID, int drawX, int drawY)
        {
            // imageID counts from 1 within the gm file
            int const imageIndex = GMFirstPictureIndex[gmID] + imageID - 1;
            ushort* const source = (ushort*)(this->gmProcessedImageData + DAT_GMImageOffsets[imageIndex]);
            OpenSHC::IO::Graphics::GmImageTypeInt const imageType = this->gmFileHeaderColorpaletteArray[gmID].ImageType;
            // One call per arm, as the original (one test with ||: quick_diff 1.0000 -> 0.6585)
            if (imageType == OpenSHC::IO::Graphics::GIT_InterfaceElement) {
                this->renderFunctionResponsibleForManyGameObjects(drawX, drawY,
                    DAT_GMImageHeaders.imh[imageIndex].width, DAT_GMImageHeaders.imh[imageIndex].height, source);
            } else if (imageType == OpenSHC::IO::Graphics::GIT_CompressedImage) {
                this->renderFunctionResponsibleForManyGameObjects(drawX, drawY,
                    DAT_GMImageHeaders.imh[imageIndex].width, DAT_GMImageHeaders.imh[imageIndex].height, source);
            } else if (imageType == OpenSHC::IO::Graphics::GIT_Animation) {
                this->renderUnitAnimation(drawX, drawY, DAT_GMImageHeaders.imh[imageIndex].width,
                    DAT_GMImageHeaders.imh[imageIndex].height, (byte*)source);
            }
        }

    }
}
}
