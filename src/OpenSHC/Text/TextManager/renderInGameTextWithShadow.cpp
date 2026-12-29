#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00475FD0
    // FUNCTION: STRONGHOLDCRUSADER 0x00475E00
    void TextManager::renderInGameTextWithShadow(TCHAR const* textAddress, int xParam, int yParam,
        TextAlignment alignment, uint foregroundColor, uint backgroundColor, int fontSize, BOOLEnum keepOffsetX,
        int blendStrength)
    {
        int const savedXOffset = this->currentXOffset;
        int const savedField24 = this->firstCharIconEnabled;
        this->drawingTextShadow = TRUE;
        this->renderTextToScreen(
            textAddress, xParam, yParam, alignment, backgroundColor, fontSize, keepOffsetX, blendStrength);
        this->currentXOffset = savedXOffset;
        this->firstCharIconSpacingEnabled = savedField24;
        this->renderTextToScreen(
            textAddress, xParam - 2, yParam - 1, alignment, foregroundColor, fontSize, keepOffsetX, blendStrength);
        this->drawingTextShadow = FALSE;
    }

}
}
