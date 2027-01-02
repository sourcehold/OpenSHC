#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00473EB0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00473EB0
    void TextManager::renderTextToScreen(char const* text, int xPos, int yPos, int alignmentOrCenterWidth, BGR24 color,
        int fontSize, BOOLEnum keepXOffset, int blendStrength)
    {
        if (keepXOffset == FALSE) {
            this->currentXOffset = 0;
        }
        if (text == NULL) {
            return;
        }
        int const textWidth = this->fontSizeClassArray[fontSize].getWidthOfText(text, strlen(text));
        if (alignmentOrCenterWidth > 0) {
            xPos += (alignmentOrCenterWidth - textWidth) / 2;
        } else if (alignmentOrCenterWidth < 0) {
            xPos -= textWidth;
        } else {
            xPos += this->currentXOffset;
        }
        this->currentXOffset += textWidth;
        this->fontSizeClassArray[fontSize].renderText(text, strlen(text), xPos, yPos, color, blendStrength);
    }
#endif

}
}
