#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424330
    // FUNCTION: STRONGHOLDCRUSADER 0x00424320
    void TextManager::renderInGameText(TCHAR const* textAddress, int xParam, int yParam, TextAlignment alignment,
        uint color1, uint color2, int fontSize, BOOLEnum keepOffsetX)
    {
        this->renderInGameTextWithShadow(
            textAddress, xParam, yParam, alignment, color1, color2, fontSize, keepOffsetX, 0);
    }

}
}
