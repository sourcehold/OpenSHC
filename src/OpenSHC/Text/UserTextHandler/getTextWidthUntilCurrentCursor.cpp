#include "../UserTextHandler.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471790
    // FUNCTION: STRONGHOLDCRUSADER 0x00471570
    int UserTextHandler::getTextWidthUntilCurrentCursor()
    {
        return DAT_TextManagerObject.getTextPrefixWidth(this->textArray[this->textArrayIndex],
            this->textCursorIndexArray[this->textArrayIndex], this->textArrayFontSizes[this->textArrayIndex]);
    }

}
}
