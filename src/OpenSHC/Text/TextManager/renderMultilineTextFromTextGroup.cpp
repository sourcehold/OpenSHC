#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424510
    // FUNCTION: STRONGHOLDCRUSADER 0x00424500
    void TextManager::renderMultilineTextFromTextGroup(eTextSections textOffsetIndex, int textNumInGroup, int xPos,
        int yPos, int maxWidth, uint color, int fontSize, int blendStrength)
    {
        this->renderMultilineText(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xPos, yPos,
            maxWidth, color, fontSize, blendStrength);
    }

}
}
