#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424480
    // FUNCTION: STRONGHOLDCRUSADER 0x00424470
    void TextManager::renderTextFromTextGroup(eTextSections offsetIndex, int numInGroup, int xParam, int yParam,
        TextAlignment alignment, uint color, int fontSize, BOOLEnum keepOffsetX, int blendStrength)
    {
        this->renderTextToScreen(this->getTextStringInGroupAtOffset(offsetIndex, numInGroup), xParam, yParam, alignment,
            color, fontSize, keepOffsetX, blendStrength);
    }

}
}
