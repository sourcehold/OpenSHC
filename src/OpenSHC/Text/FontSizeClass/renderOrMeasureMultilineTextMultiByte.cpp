#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00471F80
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00471F80
    int FontSizeClass::renderOrMeasureMultilineText(
        char* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk)
    {
        WCHAR _wideText[3000];
        DAT_WideCharMultiByteState.multiByteToWideCharWithSize(_wideText, text, strlen(text));
        return this->renderOrMeasureMultilineText(_wideText, xPos, yPos, maxWidth, color, blendStrength, modeUnk);
    }
#endif

}
}
