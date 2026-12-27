#include "../TextManager.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Text/Enums/SlantedFontSet.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Text {

    using OpenSHC::Text::Enums::SFS_LARGE_ALT_UNK;
    using OpenSHC::Text::Enums::SFS_SMALL;
    using OpenSHC::Text::Enums::SFS_SMALL_ALT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A4E0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046A2C0
    void TextManager::renderSlantedNumberDigit(int numberToRenderUnk, int xPosUnk, int yPosUnk,
        int integerPartToRenderUnk, int bgr24, SlantedFontSetInt digitSet, BOOL useCurrentXOffsetUnk)
    {
        int imageOffset = 0;
        Rendering::Colors::RGB15 const fillColor = DAT_TextureRenderCoreObject.transformBGR24ToScreenColor(bgr24);
        if (useCurrentXOffsetUnk == FALSE) {
            this->currentXOffset = 0;
        }
        switch (integerPartToRenderUnk) {
        case 0:
            imageOffset = numberToRenderUnk % 10;
            break;
        case 1:
            imageOffset = numberToRenderUnk / 10;
            if (imageOffset == 0) {
                return;
            }
            imageOffset %= 10;
            break;
        case 2:
            imageOffset = numberToRenderUnk / 100;
            if (imageOffset == 0) {
                return;
            }
            imageOffset %= 10;
            break;
        case 3:
            imageOffset = numberToRenderUnk / 1000;
            if (imageOffset == 0) {
                return;
            }
            imageOffset %= 10;
            break;
        case 4:
            imageOffset = numberToRenderUnk / 10000;
            if (imageOffset == 0) {
                return;
            }
            imageOffset %= 10;
            break;
        case 5:
            imageOffset = numberToRenderUnk / 100000;
            if (imageOffset == 0) {
                return;
            }
            imageOffset %= 10;
            break;
        case -1:
            this->currentXOffset -= 2;
            xPosUnk += 2;
            imageOffset = 10;
        }
        int glyphHeight = 17;
        if (digitSet == SFS_SMALL) {
            imageOffset += 11;
            glyphHeight = 12;
        } else if (digitSet == SFS_LARGE_ALT_UNK) {
            imageOffset += 22;
        } else if (digitSet == SFS_SMALL_ALT) {
            imageOffset += 33;
            glyphHeight = 12;
        }
        RenderTargetInt const previousDrawBuffer = DAT_TextureRenderCoreObject.drawBufferChoiceValue;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = DAT_TextManagerObject.textSurfaceTarget;
        int const imageID = imageOffset + GMFirstPictureIndex[IO::Graphics::GID_FONT_SLANTED];
        DAT_TextureRenderCoreObject.renderTextChar(this->currentXOffset + xPosUnk, glyphHeight + yPosUnk, imageID,
            FRT_BLENDED_COLOR, glyphHeight, fillColor, 0);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = previousDrawBuffer;
        this->currentXOffset += DAT_GMImageHeaders.imh[imageID].width - 2;
    }

}
}
