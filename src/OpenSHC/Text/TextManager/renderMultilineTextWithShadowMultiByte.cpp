#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472660
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472660
    void TextManager::renderMultilineTextWithShadow(
        char* text, int xPos, int yPos, int maxWidth, uint color1, uint color2, int fontSize, int blendStrength)
    {
        if (text == NULL) {
            this->isSingleLineMode = FALSE;
            return;
        }
        int const savedField24 = this->firstCharIconEnabled;
        this->drawingTextShadow = TRUE;
        this->fontSizeClassArray[fontSize].renderOrMeasureMultilineText(
            text, xPos, yPos, maxWidth, color2, blendStrength, 0);
        this->firstCharIconSpacingEnabled = savedField24;
        this->fontSizeClassArray[fontSize].renderOrMeasureMultilineText(
            text, xPos - 2, yPos - 1, maxWidth, color1, blendStrength, 0);
        this->drawingTextShadow = FALSE;
        this->isSingleLineMode = FALSE;
    }
#endif

}
}
