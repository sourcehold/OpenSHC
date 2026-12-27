#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424660
    // FUNCTION: STRONGHOLDCRUSADER 0x00424650
    void TextManager::renderLeftAlignedNumberToScreen(
        int number, int xParam, int yParam, uint color, int fontSize, BOOL keepOffsetX)
    {
        this->renderNumberToScreenWithBlend(number, xParam, yParam, TTA_LEFT, color, fontSize, keepOffsetX, 0);
    }

}
}
