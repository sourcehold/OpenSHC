#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004699C0
    // FUNCTION: STRONGHOLDCRUSADER 0x00469790
    void UserTextHandler::resetToTextIndex(int textIndex)
    {
        if (this->allowUserTextInput || textIndex < 0 || textIndex >= countof(this->textArray)) {
            return;
        }
        this->textArrayIndex = textIndex;
        this->textCursorIndexArray[textIndex] = 0;
        this->isTextEntryActive = 1;
        this->returnPressed = FALSE;
    }

}
}
