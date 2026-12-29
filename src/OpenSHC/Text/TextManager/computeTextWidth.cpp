#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004718B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00471690
    int TextManager::computeTextWidth(TCHAR const* text, int fontSize)
    {
        if (text == NULL) {
            return 0;
        }
        return this->fontSizeClassArray[fontSize].getWidthOfText(text, _tcslen(text));
    }

}
}
