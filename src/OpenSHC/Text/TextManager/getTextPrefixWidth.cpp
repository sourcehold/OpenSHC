#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A190
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F70
    int TextManager::getTextPrefixWidth(TCHAR const* text, int cursorIndex, int fontSize)
    {
        if (text == NULL) {
            return 0;
        }
        return this->fontSizeClassArray[fontSize].getWidthOfText(text, cursorIndex);
    }

}
}
