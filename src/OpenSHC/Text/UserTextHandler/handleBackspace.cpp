#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004717C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004715A0
    void UserTextHandler::handleBackspace()
    {
        if (this->textCursorIndexArray[this->textArrayIndex] <= 0) {
            return;
        }
        --this->textCursorIndexArray[this->textArrayIndex];
        this->shiftTextLeftAtCursor(this->textCursorIndexArray[this->textArrayIndex],
            this->textContentLengthArray[this->textArrayIndex] - this->textCursorIndexArray[this->textArrayIndex]);
        this->textContentLengthArray[this->textArrayIndex] = _tcslen(this->textArray[this->textArrayIndex]);
    }

}
}
