#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469B00
    // FUNCTION: STRONGHOLDCRUSADER 0x004698D0
    void UserTextHandler::moveCursorToEnd()
    {
        this->textCursorIndexArray[this->textArrayIndex] = this->textContentLengthArray[this->textArrayIndex];
    }

}
}
