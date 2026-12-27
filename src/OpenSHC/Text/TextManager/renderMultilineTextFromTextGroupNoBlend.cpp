#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424550
    // FUNCTION: STRONGHOLDCRUSADER 0x00424540
    void TextManager::renderMultilineTextFromTextGroupNoBlend(
        eTextSections textOffsetIndex, int textNumInGroup, int xPos, int yPos, int maxWidth, uint color, int fontSize)
    {
        this->renderMultilineText(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xPos, yPos,
            maxWidth, color, fontSize, 0);
    }

}
}
