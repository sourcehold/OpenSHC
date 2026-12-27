#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424690
    // FUNCTION: STRONGHOLDCRUSADER 0x00424680
    void TextManager::renderNumberToScreen(
        int number, int xParam, int yParam, TextAlignment alignment, uint color, int fontSize, BOOLEnum keepOffsetX)
    {
        this->renderNumberToScreenWithBlend(number, xParam, yParam, alignment, color, fontSize, keepOffsetX, 0);
    }

}
}
