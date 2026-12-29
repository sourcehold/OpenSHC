// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472E60
    // FUNCTION: STRONGHOLDCRUSADER 0x00472C30
    void UserTextHandler::copyIntoTextArray(TCHAR const* text)
    {
        this->clearTextAndCursor();
        _tcscpy(this->textArray[this->textArrayIndex], text);
        this->textContentLengthArray[this->textArrayIndex] = _tcslen(text);
        this->textCursorIndexArray[this->textArrayIndex] = _tcslen(text);
        this->isTextEntryActive = 1;
        this->returnPressed = FALSE;
    }

}
}
