#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00474660
    // FUNCTION: STRONGHOLDCRUSADER 0x00474430
    void TextManager::renderNumberToScreenWithBlend(int number, int xParam, int yParam, TextAlignment alignment,
        uint color, int fontSize, BOOLEnum keepOffsetX, int blendStrength)
    {
        this->fillIntegerTextBuffer(number);
        this->renderTextToScreen(
            this->integerTextBuffer, xParam, yParam, alignment, color, fontSize, keepOffsetX, blendStrength);
    }

}
}
