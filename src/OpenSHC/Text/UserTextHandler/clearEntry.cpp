#include "../UserTextHandler.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472E10
    // FUNCTION: STRONGHOLDCRUSADER 0x00472BE0
    void UserTextHandler::clearEntry(int textIndex)
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->textArray[textIndex]), 0, this->textArray[textIndex]);
        this->textContentLengthArray[textIndex] = 0;
        this->textCursorIndexArray[textIndex] = 0;
    }

}
}
