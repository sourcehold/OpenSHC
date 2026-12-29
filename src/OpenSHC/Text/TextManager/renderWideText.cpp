#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00474520
    // FUNCTION: STRONGHOLDCRUSADER 0x004742F0
    void TextManager::renderWideText(LPWSTR wideText, int xPos, int yPos, TextAlignment alignment, uint color,
        int fontSize, BOOL keepXOffset, int blendStrength)
    {
        if (keepXOffset == FALSE) {
            this->currentXOffset = 0;
        }
        if (wideText == NULL) {
            return;
        }
        // the language versions' text is wide
#ifdef UNICODE
        int const textWidth = this->fontSizeClassArray[fontSize].getWidthOfText(wideText, wcslen(wideText));
#else
        int const textWidth = this->fontSizeClassArray[fontSize].getWidthOfWideText(wideText, wcslen(wideText));
#endif
        if (alignment > 0) {
            xPos += (alignment - textWidth) / 2;
        } else if (alignment < 0) {
            xPos -= textWidth;
        } else {
            xPos += this->currentXOffset;
        }
        this->currentXOffset += textWidth;
#ifdef UNICODE
        this->fontSizeClassArray[fontSize].renderText(wideText, wcslen(wideText), xPos, yPos, color, blendStrength);
#else
        this->fontSizeClassArray[fontSize].renderWideText(wideText, wcslen(wideText), xPos, yPos, color, blendStrength);
#endif
    }

}
}
