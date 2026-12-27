#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004243A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00424390
    void TextManager::renderTextFromTextGroupWithShadowNoBlend(eTextSections textGroupIndex, int textNumInGroup,
        int xPosition, int yPosition, TextAlignment alignment, uint foregroundColor, uint backgroundColor, int fontSize,
        BOOLEnum keepOffsetX)
    {
        this->renderInGameTextWithShadow(this->getTextStringInGroupAtOffset(textGroupIndex, textNumInGroup), xPosition,
            yPosition, alignment, foregroundColor, backgroundColor, fontSize, keepOffsetX, 0);
    }

}
}
