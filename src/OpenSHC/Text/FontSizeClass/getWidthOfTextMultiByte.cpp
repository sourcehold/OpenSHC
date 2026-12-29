#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004724E0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004724E0
    int FontSizeClass::getWidthOfText(char const* text, int length)
    {
        WCHAR _wideText[3000];
        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(_wideText, text, length);
        return this->getWidthOfText(_wideText, length);
    }
#endif

}
}
