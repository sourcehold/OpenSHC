#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004559E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004557B0
        void TextureRenderCore::renderGMWithAlphaMask(
            GmID gmID, int imageID, int xPos, int yPos, GmID maskGmID, int alphaImageID, int blendStrength)
        {
            byte* const imageData = this->gmProcessedImageData;
            // Read before the zoom test (read at its use: quick_diff 1.0000 -> 0.9091)
            ushort* const alphaSurface = AlphaAndButtonSurfaceObj.surfacePtr;
            // With isZoom2 set the image is drawn blended, without the mask
            if (DAT_TextureRenderCoreObject.isZoom2) {
                int const picture = GMFirstPictureIndex[gmID] + imageID - 1;
                this->renderInterfaceOrBuildingOccupationArea(xPos, yPos, DAT_GMImageHeaders.imh[picture].width,
                    DAT_GMImageHeaders.imh[picture].height, (ushort*)(imageData + DAT_GMImageOffsets[picture]),
                    blendStrength);
                return;
            }
            // Clear the alpha surface to magenta, draw the mask into it, then draw the image through it
            int const maskPicture = GMFirstPictureIndex[maskGmID] + alphaImageID - 1;
            AlphaAndButtonSurfaceObj.currentImageWidth = DAT_GMImageHeaders.imh[maskPicture].width;
            DAT_LowLevelMemory.fillMemory_ShortValue(
                DAT_GMImageHeaders.imh[maskPicture].height * AlphaAndButtonSurfaceObj.currentImageWidth * 2,
                COL_MAGENTA.shortValue, alphaSurface);
            RenderTargetInt const savedTarget = DAT_TextureRenderCoreObject.drawBufferChoiceValue;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_BUTTON_AND_ALPHA;
            // The original draws the mask through the global instance (with this: quick_diff 1.0000 -> 0.7841)
            DAT_TextureRenderCoreObject.renderGM((eGM)maskGmID, alphaImageID, 0, 0);
            int const picture = GMFirstPictureIndex[gmID] + imageID - 1;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = savedTarget;
            this->renderGmWithPreparedAlphaMask(xPos, yPos, DAT_GMImageHeaders.imh[picture].width,
                DAT_GMImageHeaders.imh[picture].height, (ushort*)(imageData + DAT_GMImageOffsets[picture]),
                blendStrength);
        }

    }
}
}
