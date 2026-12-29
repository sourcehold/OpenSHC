#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473CA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00473A70
    void TextManager::renderMultilineText(
        TCHAR* text, int xPos, int yPos, int maxWidth, uint color, int fontSize, int blendStrength)
    {
        if (text != NULL) {
            this->fontSizeClassArray[fontSize].renderOrMeasureMultilineText(
                text, xPos, yPos, maxWidth, color, blendStrength, 0);
        }
        this->isSingleLineMode = FALSE;
    }

}
}
