#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // The language versions have wide text and no copy of this (FontSizeClass.hpp)
#ifndef UNICODE
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004739E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004737B0
    int FontSizeClass::renderWideText(
        LPWSTR wideText, int textLength, int xPos, int yPos, BGR24 color, int blendStrength)
    {
        CHAR _text[3000];
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(_text, wideText, textLength);
        return this->renderText(_text, textLength, xPos, yPos, color, blendStrength);
    }
#endif

}
}
