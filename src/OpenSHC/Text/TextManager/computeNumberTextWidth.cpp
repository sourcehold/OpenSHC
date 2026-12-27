#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004718F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004716D0
    int TextManager::computeNumberTextWidth(int numberInt, int fontSize)
    {
        this->fillIntegerTextBuffer(numberInt);
        if (!this->integerTextBuffer) {
            return 0;
        }
        return this->fontSizeClassArray[fontSize].getWidthOfText(
            this->integerTextBuffer, strlen(this->integerTextBuffer));
    }

}
}
