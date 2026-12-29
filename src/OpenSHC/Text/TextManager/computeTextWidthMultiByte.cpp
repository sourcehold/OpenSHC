#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00473F50
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00473F50
    int TextManager::computeTextWidth(char const* text, int fontSize)
    {
        if (text == NULL) {
            return 0;
        }
        return this->fontSizeClassArray[fontSize].getWidthOfText(text, strlen(text));
    }
#endif

}
}
