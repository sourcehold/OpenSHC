#include "../UserTextHandler.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/Enums/TextInputCapacity.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

    using OpenSHC::Text::Enums::TIC_AVAILABLE;
    using OpenSHC::Text::Enums::TIC_FULL;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472EE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00472CB0
    TextInputCapacity UserTextHandler::isTextInputAtCapacity()
    {
        int const textWidth = DAT_TextManagerObject.computeTextWidth(
            this->textArray[this->textArrayIndex], this->textArrayFontSizes[this->textArrayIndex]);
        if (textWidth >= this->textBoxMaxTextWidthDimensionArray[this->textArrayIndex]) {
            return TIC_FULL;
        }
        if (this->textCursorIndexArray[this->textArrayIndex] >= this->textBoxMaxCharactersArray[this->textArrayIndex]) {
            return TIC_FULL;
        }
        return TIC_AVAILABLE;
    }

}
}
