#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004244D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004244C0
    int TextManager::computeMultilineTextHeightFromTextGroup(
        eTextSections textOffsetIndex, int textNumInGroup, int maxWidth, int fontSize)
    {
        return this->fontSizeClassArray[fontSize].renderOrMeasureMultilineText(
            this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), 0, 0, maxWidth, 0, 0, 1);
    }

}
}
