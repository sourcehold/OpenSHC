#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004243F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004243E0
    void TextManager::renderTextFromTextGroupNoBlend(eTextSections textOffsetIndex, int textNumInGroup, int xParam,
        int yParam, TextAlignment alignment, uint color, int fontSize, BOOLEnum keepOffsetX)
    {
        this->renderTextToScreen(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xParam, yParam,
            alignment, color, fontSize, keepOffsetX, 0);
    }

}
}
