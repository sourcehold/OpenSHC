#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A940
    // FUNCTION: STRONGHOLDCRUSADER 0x0046A720
    int TextManager::getCharWidth(char character, int fontSize)
    {
        return this->fontSizeClassArray[fontSize].getCharAdvanceWidth(character);
    }

}
}
