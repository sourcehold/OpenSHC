#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473D80
    // FUNCTION: STRONGHOLDCRUSADER 0x00473B50
    void TextManager::renderMultilineWideTextWithShadow(
        LPWSTR wideText, int xPos, int yPos, int maxWidth, uint color1, uint color2, int fontSize, int blendStrength)
    {
        if (wideText == NULL) {
            this->isSingleLineMode = FALSE;
            return;
        }
        int const savedField24 = this->firstCharIconEnabled;
        this->drawingTextShadow = TRUE;
        // the language versions' text is wide
#ifdef UNICODE
        this->fontSizeClassArray[fontSize].renderOrMeasureMultilineText(
            wideText, xPos, yPos, maxWidth, color2, blendStrength, 0);
        this->firstCharIconSpacingEnabled = savedField24;
        this->fontSizeClassArray[fontSize].renderOrMeasureMultilineText(
            wideText, xPos - 2, yPos - 1, maxWidth, color1, blendStrength, 0);
#else
        this->fontSizeClassArray[fontSize].renderOrMeasureMultilineWideText(
            wideText, xPos, yPos, maxWidth, color2, blendStrength, 0);
        this->firstCharIconSpacingEnabled = savedField24;
        this->fontSizeClassArray[fontSize].renderOrMeasureMultilineWideText(
            wideText, xPos - 2, yPos - 1, maxWidth, color1, blendStrength, 0);
#endif
        this->drawingTextShadow = FALSE;
        this->isSingleLineMode = FALSE;
    }

}
}
