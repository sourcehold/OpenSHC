#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x004245D0
    void TextManager::renderSingleLineTextFromTextGroup(eTextSections textOffsetIndex, int textNumInGroup, int xPos,
        int yPos, int maxWidth, uint color, int fontSize, int blendStrength)
    {
        this->isSingleLineMode = TRUE;
        this->renderMultilineText(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xPos, yPos,
            maxWidth, color, fontSize, blendStrength);
    }

}
}
