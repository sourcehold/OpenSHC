#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/Graphics/GmImageType.hpp"
#include "OpenSHC/IO/Graphics/GmImageTypeInt.hpp"
#include "OpenSHC/Rendering/ColorMode.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::IO::Graphics::GmImageTypeInt;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455B60
        // FUNCTION: STRONGHOLDCRUSADER 0x00455930
        void TextureRenderCore::adaptGmColorsToRGB565IfRequired(int gmID, int imageIndex)
        {
            if (DAT_WindowAndDirectDraw.colorBitMode != OpenSHC::Rendering::RGB_565) {
                return;
            }
            GmImageTypeInt const imageType = this->gmFileHeaderColorpaletteArray[gmID].ImageType;
            if (imageType == OpenSHC::IO::Graphics::GIT_InterfaceElement
                || imageType == OpenSHC::IO::Graphics::GIT_Font) {
                this->transformTgxCompressedImageToRGB565(imageIndex);
            } else if (imageType == OpenSHC::IO::Graphics::GIT_UncompressedImageWithTransparency) {
                this->transformUncompressedImageSkippingTransparencyMarkerToRGB565(imageIndex);
            } else if (imageType == OpenSHC::IO::Graphics::GIT_CompressedImage) {
                this->transformTgxCompressedImageToRGB565(imageIndex);
            } else if (imageType == OpenSHC::IO::Graphics::GIT_Tileset) {
                this->transformTilesetToRGB565(imageIndex);
            } else if (imageType == OpenSHC::IO::Graphics::GIT_UncompressedImage) {
                this->transformUncompressedImageToRGB565(imageIndex);
            }
        }

    }
}
}
