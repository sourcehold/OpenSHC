#include "../FontSizeClass.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473870
    // FUNCTION: STRONGHOLDCRUSADER 0x00473640
    int FontSizeClass::renderChar(byte charId, int xPos, int yPosUnk, int bgr24, int blendStrengthUnk)
    {
        int _xPos = xPos;
        int const _yPos = yPosUnk;

        Rendering::Enums::RenderTarget renderTargetTemp
            = (Rendering::Enums::RenderTarget)DAT_TextureRenderCoreObject.drawBufferChoiceValue;

        Rendering::Colors::RGB15 const _fillColorUnk = DAT_TextureRenderCoreObject.transformBGR24ToScreenColor(bgr24);
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = DAT_TextManagerObject.textSurfaceTarget;

        if (this->fontStartImageId_0x8 == -1) {
            this->fontStartImageId_0x8 = GMFirstPictureIndex[this->fontGmID_0x0] + this->numberOfFontStartInGm_0x4 - 1;
        }

        int imageSeqID
            = DAT_TextInputDefinedData.CharToImageSeqIDMapping[DAT_TextManagerObject.isAlternativeCodePage][charId];

        if (_xPos + this->whiteSpaceWidth_0x1c * 5 > DAT_TextManagerObject.textClipMin
            && _xPos < DAT_TextManagerObject.textClipMax) {

            if (imageSeqID == -1) {
                if (charId >= ' ') {
                    if (DAT_TextManagerObject.helpTextLinkActive != 0) {
                        DAT_PencilRenderCore.drawLine(_xPos, this->baselineOffset_0x10 + 2 + _yPos,
                            this->whiteSpaceWidth_0x1c + _xPos, this->baselineOffset_0x10 + 2 + _yPos, _fillColorUnk);
                    }
                    _xPos += this->whiteSpaceWidth_0x1c;
                }
            } else {
                imageSeqID += this->fontStartImageId_0x8;
                DAT_TextureRenderCoreObject.renderTextChar(_xPos, _yPos + this->baselineOffset_0x10, imageSeqID,
                    (FontRenderType)this->renderType_0xc, this->lineHeight_0x14, _fillColorUnk, blendStrengthUnk);
                _xPos += DAT_GMImageHeaders.imh[imageSeqID].width + this->letterSpacing_0x18
                    + DAT_TextureRenderCoreObject.charExtraAdvance;
            }
        } else {
            if (imageSeqID == -1) {
                if (charId >= ' ') {
                    _xPos += this->whiteSpaceWidth_0x1c;
                }
            } else {
                imageSeqID += this->fontStartImageId_0x8;
                _xPos += DAT_GMImageHeaders.imh[imageSeqID].width + this->letterSpacing_0x18;
            }
        }
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = renderTargetTemp;
        return _xPos;
    }

}
}
