#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472450
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472450
    int FontSizeClass::renderText(
        char const* text, int textLength, int xPos, int yPos, BGR24 color, int blendStrength)
    {
        WCHAR _wideText[3000];
        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(_wideText, text, textLength);
        return this->renderText(_wideText, textLength, xPos, yPos, color, blendStrength);
    }
#endif

}
}
