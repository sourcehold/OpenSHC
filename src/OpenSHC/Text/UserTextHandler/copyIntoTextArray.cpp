// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472E60
    // FUNCTION: STRONGHOLDCRUSADER 0x00472C30
    void UserTextHandler::copyIntoTextArray(char const* text)
    {
        this->clearTextAndCursor();
        strcpy(this->textArray[this->textArrayIndex], text);
        this->textContentLengthArray[this->textArrayIndex] = strlen(text);
        this->textCursorIndexArray[this->textArrayIndex] = strlen(text);
        this->isTextEntryActive = 1;
        this->returnPressed = FALSE;
    }

}
}
