#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A170
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F50
    void TextManager::trimText(TCHAR* text, int allowedWidth, int fontSize)
    {
        this->fontSizeClassArray[fontSize].wrapTextIntoLines(text, allowedWidth);
    }

}
}
