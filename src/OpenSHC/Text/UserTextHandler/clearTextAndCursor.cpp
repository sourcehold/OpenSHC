#include "../UserTextHandler.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472DC0
    // FUNCTION: STRONGHOLDCRUSADER 0x00472B90
    void UserTextHandler::clearTextAndCursor()
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(
            sizeof(this->textArray[this->textArrayIndex]), 0, this->textArray[this->textArrayIndex]);
        this->textContentLengthArray[this->textArrayIndex] = 0;
        this->textCursorIndexArray[this->textArrayIndex] = 0;
        this->isTextEntryActive = 1;
        this->returnPressed = FALSE;
    }

}
}
