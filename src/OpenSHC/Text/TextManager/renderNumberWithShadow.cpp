#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004745C0
    // FUNCTION: STRONGHOLDCRUSADER 0x00474390
    void TextManager::renderNumberWithShadow(int number, int xPosition, int yPosition, TextAlignment alignment,
        uint foregroundColor, uint backgroundColor, int fontSize, BOOLEnum keepOffsetX, int blendStrength)
    {
        this->fillIntegerTextBuffer(number);
        int const savedXOffset = this->currentXOffset;
        int const savedField24 = this->firstCharIconEnabled;
        this->drawingTextShadow = TRUE;
        this->renderTextToScreen(this->integerTextBuffer, xPosition, yPosition, alignment, backgroundColor, fontSize,
            keepOffsetX, blendStrength);
        this->currentXOffset = savedXOffset;
        this->firstCharIconSpacingEnabled = savedField24;
        this->renderTextToScreen(this->integerTextBuffer, xPosition - 1, yPosition - 1, alignment, foregroundColor,
            fontSize, keepOffsetX, blendStrength);
        this->drawingTextShadow = FALSE;
    }

}
}
