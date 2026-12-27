#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Text/FontRenderType.hpp"

#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using IO::Graphics::GmID;
        using Text::FontRenderType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455770
        // FUNCTION: STRONGHOLDCRUSADER 0x00455540
        void TextureRenderCore::renderTextChar(int xPos, int yPos, int imageId, FontRenderType renderType,
            int lineHeight, ushort fillColor, int blendStrength)
        {
            ushort* const imageSource = (ushort*)(DAT_GMImageOffsets[imageId] + this->gmProcessedImageData);
            this->charExtraAdvance = 0;
            if (DAT_TextManagerObject.firstCharIconEnabled != 0
                || DAT_TextManagerObject.firstCharIconSpacingEnabled != 0) {
                int shadowOffset = 0;
                if (DAT_TextManagerObject.drawingTextShadow) {
                    shadowOffset = 2;
                }
                int iconImageID = 0;
                int iconOffsetY = 0;
                if (lineHeight == 27) {
                    iconImageID = 19;
                    iconOffsetY = 3;
                } else if (lineHeight == 20) {
                    iconImageID = 20;
                    iconOffsetY = 2;
                }
                if (iconImageID != 0) {
                    int const iconWidth
                        = DAT_GMImageHeaders
                              .imh[GMFirstPictureIndex[IO::Graphics::GID_INTERFACE_ICONS_3] + iconImageID - 1]
                              .width;
                    int const iconX = xPos;
                    xPos += (iconWidth - DAT_GMImageHeaders.imh[imageId].width) / 2 + shadowOffset;
                    if (DAT_TextManagerObject.firstCharIconEnabled != 0 && blendStrength != 32) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(IO::Graphics::GID_INTERFACE_ICONS_3,
                            iconImageID, iconX, iconOffsetY - lineHeight + yPos, blendStrength);
                    }
                    this->charExtraAdvance = iconWidth - DAT_GMImageHeaders.imh[imageId].width + 3;
                }
                if (DAT_TextManagerObject.firstCharIconEnabled != 0) {
                    DAT_TextManagerObject.firstCharIconEnabled = 0;
                }
                if (DAT_TextManagerObject.firstCharIconSpacingEnabled != 0) {
                    DAT_TextManagerObject.firstCharIconSpacingEnabled = 0;
                }
            }
            if (blendStrength == 32) {
                return;
            }
            if (DAT_TextManagerObject.isGlyphBoxHidden == 0) {
                int const top = yPos - DAT_GMImageHeaders.imh[imageId].tileOffset;
                DAT_PencilRenderCore.drawColorBox(xPos - 1, top - 2, DAT_GMImageHeaders.imh[imageId].width + 1 + xPos,
                    top + 2 + lineHeight, COL_WHITE.shortValue);
            }
            if (DAT_TextManagerObject.helpTextLinkActive) {
                DAT_PencilRenderCore.drawLine(
                    xPos, yPos + 2, DAT_GMImageHeaders.imh[imageId].width + xPos, yPos + 2, fillColor);
            }
            switch (renderType) {
            case Text::FRT_COLOR:
                this->renderTgxInSolidColor(xPos, yPos - DAT_GMImageHeaders.imh[imageId].tileOffset,
                    DAT_GMImageHeaders.imh[imageId].width, DAT_GMImageHeaders.imh[imageId].height, imageSource,
                    fillColor);
                break;
            case Text::FRT_BLENDED_COLOR:
                this->renderTgxInBlendedColor(xPos, yPos - DAT_GMImageHeaders.imh[imageId].tileOffset,
                    DAT_GMImageHeaders.imh[imageId].width, DAT_GMImageHeaders.imh[imageId].height, imageSource,
                    fillColor, blendStrength);
                break;
            case Text::FRT_RAW:
                this->renderFunctionResponsibleForManyGameObjects(xPos,
                    yPos - DAT_GMImageHeaders.imh[imageId].tileOffset, DAT_GMImageHeaders.imh[imageId].width,
                    DAT_GMImageHeaders.imh[imageId].height, imageSource);
                break;
            }
        }

    }
}
}
