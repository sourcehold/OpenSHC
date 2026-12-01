#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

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
