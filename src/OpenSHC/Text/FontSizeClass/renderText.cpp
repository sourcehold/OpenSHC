#include "../FontSizeClass.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

#ifdef UNICODE
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#endif

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00469F30
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00469F30
    int FontSizeClass::renderText(TCHAR const* text, int textLength, int xPos, int yPos, BGR24 color, int blendStrength)
    {
        yPos += this->yOffset;
        HDC const dc = DAT_WindowAndDirectDraw.getSurfaceDC(DAT_TextManagerObject.textSurfaceTarget);
        if (DAT_TextManagerObject.isGlyphBoxHidden) {
            SetBkMode(dc, TRANSPARENT);
        } else {
            SetBkMode(dc, OPAQUE);
        }
        SetTextColor(dc, color);
        SelectObject(dc, this->hgdiobj);
        SIZE size;
        GetTextExtentPoint32(dc, text, textLength, &size);
        RECT clip;
        if (DAT_TextManagerObject.textSurfaceTarget != 0) {
            clip.top = DAT_TextureRenderCoreObject.mapGameSurfaceHeightRange.start;
            clip.bottom = DAT_TextureRenderCoreObject.mapGameSurfaceHeightRange.end;
            clip.left = 0;
            clip.right = 8112;
        } else {
            clip.top = DAT_TextureRenderCoreObject.screenMenuSurfaceHeightRange.start;
            clip.bottom = DAT_TextureRenderCoreObject.screenMenuSurfaceHeightRange.end;
            clip.left = DAT_TextManagerObject.textClipMin;
            clip.right = DAT_TextManagerObject.textClipMax;
        }
        ExtTextOut(dc, xPos, yPos, ETO_CLIPPED, &clip, text, textLength, NULL);
        DAT_WindowAndDirectDraw.releaseSurfaceDC(dc, DAT_TextManagerObject.textSurfaceTarget);
        return size.cx;
    }
#else
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472F90
    // FUNCTION: STRONGHOLDCRUSADER 0x00472D60
    int FontSizeClass::renderText(TCHAR const* text, int textLength, int xPos, int yPos, BGR24 color, int blendStrength)
    {
        int _xPos = xPos;
        int _yPos = yPos;

        Rendering::Colors::RGB15 const fillColor = DAT_TextureRenderCoreObject.transformBGR24ToScreenColor(color);
        Rendering::Enums::RenderTarget const _drawBufferTempUnk
            = (Rendering::Enums::RenderTarget)DAT_TextureRenderCoreObject.drawBufferChoiceValue;

        DAT_TextureRenderCoreObject.drawBufferChoiceValue = DAT_TextManagerObject.textSurfaceTarget;

        if (this->fontStartImageId_0x8 == -1) {
            this->fontStartImageId_0x8 = GMFirstPictureIndex[this->fontGmID_0x0] + this->numberOfFontStartInGm_0x4 - 1;
        }

        for (int i = 0; i < textLength; ++i) {
            byte const currentChar = text[i];

            int imageSeqId = DAT_TextInputDefinedData
                                 .CharToImageSeqIDMapping[DAT_TextManagerObject.isAlternativeCodePage][currentChar];

            if (_xPos + this->whiteSpaceWidth_0x1c * 5 > DAT_TextManagerObject.textClipMin
                && _xPos < DAT_TextManagerObject.textClipMax) {

                if (imageSeqId == -1) {
                    if (currentChar >= ' ') {
                        if (DAT_TextManagerObject.helpTextLinkActive) {
                            int const lineY = this->baselineOffset_0x10 + _yPos + 2;
                            DAT_PencilRenderCore.drawLine(
                                _xPos, lineY, _xPos + this->whiteSpaceWidth_0x1c, lineY, fillColor);
                        }
                        _xPos += this->whiteSpaceWidth_0x1c;
                    } else if (currentChar == '\n') {
                        _yPos += this->baselineOffset_0x10 / 3 + this->baselineOffset_0x10;
                        _xPos = xPos;
                    }

                } else {
                    imageSeqId += this->fontStartImageId_0x8;
                    DAT_TextureRenderCoreObject.renderTextChar(_xPos, this->baselineOffset_0x10 + _yPos, imageSeqId,
                        (FontRenderType)this->renderType_0xc, this->lineHeight_0x14, fillColor, blendStrength);
                    _xPos += DAT_GMImageHeaders.imh[imageSeqId].width + this->letterSpacing_0x18
                        + DAT_TextureRenderCoreObject.charExtraAdvance;
                }
            } else if (imageSeqId == -1) {
                if (currentChar >= ' ') {
                    _xPos += this->whiteSpaceWidth_0x1c;
                } else if (currentChar == '\n') {
                    _yPos += this->baselineOffset_0x10 / 3 + this->baselineOffset_0x10;
                    _xPos = xPos;
                }
            } else {
                _xPos
                    += DAT_GMImageHeaders.imh[this->fontStartImageId_0x8 + imageSeqId].width + this->letterSpacing_0x18;
            }
        }

        DAT_TextureRenderCoreObject.drawBufferChoiceValue = _drawBufferTempUnk;
        return _xPos;
    }
#endif

}
}
