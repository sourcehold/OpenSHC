#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424590
    // FUNCTION: STRONGHOLDCRUSADER 0x00424580
    void TextManager::renderMultilineTextFromTextGroupWithShadow(eTextSections textOffsetIndex, int textNumInGroup,
        int xPos, int yPos, int maxWidth, uint color1, uint color2, int fontSize, int blendStrength)
    {
        this->renderMultilineTextWithShadow(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xPos,
            yPos, maxWidth, color1, color2, fontSize, blendStrength);
    }

}
}
