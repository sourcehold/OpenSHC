#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x00424580
    void TextManager::renderMultilineText3Unk(eTextSections textOffsetIndex, int textNumInGroup, int xPos, int yPos,
        int maxWidth, uint color1, uint color2, int fontSize, int blendStrength)
    {
        this->renderMultilineText6Unk(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xPos, yPos,
            maxWidth, color1, color2, fontSize, blendStrength);
    }

}
}
