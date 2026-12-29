#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00474480
    // FUNCTION: STRONGHOLDCRUSADER 0x00474250
    void TextManager::renderTextToScreen(TCHAR const* text, int xPos, int yPos, int alignmentOrCenterWidth, BGR24 color,
        int fontSize, BOOLEnum keepXOffset, int blendStrength)
    {
        if (keepXOffset == FALSE) {
            this->currentXOffset = 0;
        }
        if (text == NULL) {
            return;
        }
        int const textWidth = this->fontSizeClassArray[fontSize].getWidthOfText(text, _tcslen(text));
        if (alignmentOrCenterWidth > 0) {
            xPos += (alignmentOrCenterWidth - textWidth) / 2;
        } else if (alignmentOrCenterWidth < 0) {
            xPos -= textWidth;
        } else {
            xPos += this->currentXOffset;
        }
        this->currentXOffset += textWidth;
        this->fontSizeClassArray[fontSize].renderText(text, _tcslen(text), xPos, yPos, color, blendStrength);
    }

}
}
