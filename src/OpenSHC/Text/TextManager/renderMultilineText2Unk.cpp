#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x00424540
    void TextManager::renderMultilineText2Unk(
        eTextSections textOffsetIndex, int textNumInGroup, int xPos, int yPos, int maxWidth, uint color, int fontSize)
    {
        this->renderMultilineText5Unk(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xPos, yPos,
            maxWidth, color, fontSize, 0);
    }

}
}
