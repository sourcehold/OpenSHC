#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

#ifdef UNICODE
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#endif

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046A030
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046A030
    int FontSizeClass::getWidthOfText(TCHAR const* text, int length)
    {
        HDC const dc = DAT_WindowAndDirectDraw.getSurfaceDC(DAT_TextManagerObject.textSurfaceTarget);
        SelectObject(dc, this->hgdiobj);
        SIZE size;
        GetTextExtentPoint32(dc, text, length, &size);
        DAT_WindowAndDirectDraw.releaseSurfaceDC(dc, DAT_TextManagerObject.textSurfaceTarget);
        return size.cx;
    }
#else
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469CA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00469A70
    int FontSizeClass::getWidthOfText(TCHAR const* text, int length)
    {
        int _currentLineWidthUnk = 0;
        int _maxSingleLineWidth = -1;

        int pendingFirstGlyphAdjustUnk = DAT_TextManagerObject.firstCharIconEnabled;
        if (DAT_TextManagerObject.firstCharIconEnabled <= DAT_TextManagerObject.firstCharIconSpacingEnabled) {
            pendingFirstGlyphAdjustUnk = DAT_TextManagerObject.firstCharIconSpacingEnabled;
        }

        int firstGlyphAdjustImageIdUnk = 0;
        if (this->fontStartImageId_0x8 == -1) {
            this->fontStartImageId_0x8 = GMFirstPictureIndex[this->fontGmID_0x0] - 1 + this->numberOfFontStartInGm_0x4;
        }

        for (int _textIndex = 0; _textIndex < length; ++_textIndex) {
            byte _char = text[_textIndex];

            int imageID
                = DAT_TextInputDefinedData.CharToImageSeqIDMapping[DAT_TextManagerObject.isAlternativeCodePage][_char];
            if (imageID == -1) {
                if (_char >= ' ') {
                    _currentLineWidthUnk += this->whiteSpaceWidth_0x1c;
                } else if (_char == '\n' && _currentLineWidthUnk > _maxSingleLineWidth) {
                    _maxSingleLineWidth = _currentLineWidthUnk;
                    _currentLineWidthUnk = 0;
                }
            } else {
                imageID += this->fontStartImageId_0x8;
                if (pendingFirstGlyphAdjustUnk != 0) {
                    pendingFirstGlyphAdjustUnk = 0;

                    if (this->lineHeight_0x14 == 27) {
                        firstGlyphAdjustImageIdUnk = 19;
                    }

                    if (this->lineHeight_0x14 == 20) {
                        firstGlyphAdjustImageIdUnk = 20;
                    }

                    if (firstGlyphAdjustImageIdUnk != 0) {
                        _currentLineWidthUnk += 3
                            + DAT_GMImageHeaders.imh[GMFirstPictureIndex[156] + firstGlyphAdjustImageIdUnk - 1].width
                            - DAT_GMImageHeaders.imh[imageID].width - this->letterSpacing_0x18;
                    }
                }
                _currentLineWidthUnk += DAT_GMImageHeaders.imh[imageID].width + this->letterSpacing_0x18;
            }
        }
        if (_currentLineWidthUnk <= _maxSingleLineWidth) {
            _currentLineWidthUnk = _maxSingleLineWidth;
        }

        return _currentLineWidthUnk;
    }
#endif

}
}
