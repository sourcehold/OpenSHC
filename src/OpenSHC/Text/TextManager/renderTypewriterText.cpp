#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473E10
    // FUNCTION: STRONGHOLDCRUSADER 0x00473BE0
    void TextManager::renderTypewriterText(
        int lengthUnk, int otherBlendValueUnk, int xPos, int yPos, uint color, int fontSize)
    {
        this->fontSizeClassArray[fontSize].renderWrappedLinesUpToCharCount(
            lengthUnk, otherBlendValueUnk, xPos, yPos, color);
    }

}
}
