#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x004244C0
    int TextManager::renderMultilineText2(eTextSections textOffsetIndex, int textNumInGroup, int maxWidth, int fontSize)
    {
        return this->fontSizeClassArray[fontSize].renderMultilineTextUnk(
            this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), 0, 0, maxWidth, 0, 0, 1);
    }

}
}
