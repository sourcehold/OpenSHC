#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // The language versions have wide text and no copy of this (FontSizeClass.hpp)
#ifndef UNICODE
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471830
    // FUNCTION: STRONGHOLDCRUSADER 0x00471610
    int FontSizeClass::getWidthOfWideText(LPWSTR wideText, int numberOfChars)
    {
        CHAR _charStringBuffer[3000];
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(_charStringBuffer, wideText, numberOfChars);
        return this->getWidthOfText(_charStringBuffer, numberOfChars);
    }
#endif

}
}
