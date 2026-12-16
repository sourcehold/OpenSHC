#include "../UserTextHandler.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x00471570
    int UserTextHandler::getTextWidthUntilCurrentCursor()
    {
        return DAT_TextManagerObject.getTextWidthTillCursorUnk(this->textArray[this->textArrayIndex],
            this->textCursorIndexArray[this->textArrayIndex], this->textArrayFontSizes[this->textArrayIndex]);
    }

}
}
