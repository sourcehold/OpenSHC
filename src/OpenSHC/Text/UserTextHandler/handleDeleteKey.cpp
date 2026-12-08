#include "../UserTextHandler.func.hpp"

#include "OpenSHC/Text/Enums/TextInputCapacity.hpp"

namespace OpenSHC {
namespace Text {

    using OpenSHC::Text::Enums::TIC_FULL;

    // FUNCTION: STRONGHOLDCRUSADER 0x00472D00
    void UserTextHandler::handleDeleteKey()
    {
        if (MACRO_CALL_MEMBER(UserTextHandler_Func::isTextInputAtCapacity, this)() == TIC_FULL) {
            return;
        }
        MACRO_CALL_MEMBER(UserTextHandler_Func::shiftTextLeftAtCursor, this)(
            this->textCursorIndexArray[this->textArrayIndex],
            this->textContentLengthArray[this->textArrayIndex] - this->textCursorIndexArray[this->textArrayIndex]);
        this->textContentLengthArray[this->textArrayIndex] = strlen(this->textArray[this->textArrayIndex]);
    }

}
}
