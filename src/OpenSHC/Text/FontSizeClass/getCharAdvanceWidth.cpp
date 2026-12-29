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
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046A090
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046A090
    int FontSizeClass::getCharAdvanceWidth(TBYTE charUnk)
    {
        HDC const dc = DAT_WindowAndDirectDraw.getSurfaceDC(DAT_TextManagerObject.textSurfaceTarget);
        SelectObject(dc, this->hgdiobj);
        SIZE size;
        GetTextExtentPoint32(dc, &charUnk, 1, &size);
        DAT_WindowAndDirectDraw.releaseSurfaceDC(dc, DAT_TextManagerObject.textSurfaceTarget);
        return size.cx;
    }
#else
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A040
    // FUNCTION: STRONGHOLDCRUSADER 0x00469E10
    int FontSizeClass::getCharAdvanceWidth(TBYTE charUnk)
    {
        int _width = 0;
        if (this->fontStartImageId_0x8 == -1) {
            this->fontStartImageId_0x8 = GMFirstPictureIndex[this->fontGmID_0x0] + this->numberOfFontStartInGm_0x4 - 1;
        }

        int const imageSeqID
            = DAT_TextInputDefinedData.CharToImageSeqIDMapping[DAT_TextManagerObject.isAlternativeCodePage][charUnk];

        if (imageSeqID == -1) {
            if (charUnk >= ' ') {
                return this->whiteSpaceWidth_0x1c;
            }
        } else {
            _width = DAT_GMImageHeaders.imh[this->fontStartImageId_0x8 + imageSeqID].width + this->letterSpacing_0x18;
        }
        return _width;
    }
#endif

}
}
