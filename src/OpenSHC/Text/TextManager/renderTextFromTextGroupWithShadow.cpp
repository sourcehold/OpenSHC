#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424430
    // FUNCTION: STRONGHOLDCRUSADER 0x00424420
    void TextManager::renderTextFromTextGroupWithShadow(eTextSections textOffsetIndex, int textNumInGroup, int xParam,
        int yParam, TextAlignment alignment, uint color1, uint color2, int fontSize, BOOLEnum keepOffsetX,
        int blendStrength)
    {
        this->renderInGameTextWithShadow(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), xParam,
            yParam, alignment, color1, color2, fontSize, keepOffsetX, blendStrength);
    }

}
}
