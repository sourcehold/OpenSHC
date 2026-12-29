#include "../UserTextHandler.func.hpp"

#include "OpenSHC/Text/Enums/TextInputCapacity.hpp"

namespace OpenSHC {
namespace Text {

    using OpenSHC::Text::Enums::TIC_FULL;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472F30
    // FUNCTION: STRONGHOLDCRUSADER 0x00472D00
    void UserTextHandler::handleDeleteKey()
    {
        if (this->isTextInputAtCapacity() == TIC_FULL) {
            return;
        }
        this->shiftTextLeftAtCursor(this->textCursorIndexArray[this->textArrayIndex],
            this->textContentLengthArray[this->textArrayIndex] - this->textCursorIndexArray[this->textArrayIndex]);
        this->textContentLengthArray[this->textArrayIndex] = _tcslen(this->textArray[this->textArrayIndex]);
    }

}
}
