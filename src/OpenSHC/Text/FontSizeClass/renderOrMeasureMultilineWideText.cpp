#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // The language versions have wide text and no copy of this (FontSizeClass.hpp)
#ifndef UNICODE
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473530
    // FUNCTION: STRONGHOLDCRUSADER 0x00473300
    int FontSizeClass::renderOrMeasureMultilineWideText(
        LPWSTR _wideText, int xPos, int yPos, int maxWidth, uint color, int blendStrength, int modeUnk)
    {
        CHAR _convertedText[3000];
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(_convertedText, _wideText, wcslen(_wideText));
        return this->renderOrMeasureMultilineText(_convertedText, xPos, yPos, maxWidth, color, blendStrength, modeUnk);
    }
#endif

}
}
