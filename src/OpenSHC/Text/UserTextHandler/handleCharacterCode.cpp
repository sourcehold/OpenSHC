#include "../UserTextHandler.func.hpp"

#include "OpenSHC/Text/Enums/TextInputCapacity.hpp"

#include "OpenSHC/Globals/DAT_InsertKeyState.hpp"
#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"

namespace OpenSHC {
namespace Text {

    using OpenSHC::Text::Enums::TIC_FULL;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00474340
    // FUNCTION: STRONGHOLDCRUSADER 0x00474110
    void UserTextHandler::handleCharacterCode(ushort characterCode)
    {
        if (this->isTextEntryActive == 0) {
            return;
        }

        // The language versions take every character and filter the first 256 only
#ifdef UNICODE
        if (characterCode < 0x100)
#else
        characterCode &= 0xff;
#endif
        {
            if (this->textArrayIndex == TAIT_TWO__FILTER_A || this->textArrayIndex == TAIT_THREE__FILTER_A) {
                if (DAT_TextInputDefinedData.UserTextHandler_CharacterFilter_A_2_3[characterCode] == 0) {
                    return;
                }
            } else if (this->textArrayIndex == TAIT_FIVE__NUMERIC_DOT || this->textArrayIndex == TAIT_SIX__NUMERIC_ONLY
                || this->textArrayIndex == TAIT_SEVEN__NUMERIC_ONLY) {
                if (characterCode < '0' || characterCode > '9') {
                    if (this->textArrayIndex != TAIT_FIVE__NUMERIC_DOT) {
                        return;
                    }
                    if (characterCode != '.') {
                        return;
                    }
                }
            } else if (DAT_TextInputDefinedData.UserTextHandler_CharacterFilter_B_1_8_9[characterCode] == 0) {
                return;
            }
        }

        if (this->isTextInputAtCapacity() == TIC_FULL) {
            return;
        }

        if (DAT_InsertKeyState.insert != 0
            && this->textContentLengthArray[this->textArrayIndex]
                < this->textBoxMaxCharactersArray[this->textArrayIndex]) {
            this->shiftTextRightAtCursor(this->textCursorIndexArray[this->textArrayIndex],
                this->textContentLengthArray[this->textArrayIndex] - this->textCursorIndexArray[this->textArrayIndex]);
        }

        if (this->textContentLengthArray[this->textArrayIndex]
            >= this->textBoxMaxCharactersArray[this->textArrayIndex]) {
            return;
        }

        this->textArray[this->textArrayIndex][this->textCursorIndexArray[this->textArrayIndex]] = characterCode;
        ++this->textCursorIndexArray[this->textArrayIndex];
        if (this->textCursorIndexArray[this->textArrayIndex] > this->textBoxMaxCharactersArray[this->textArrayIndex]) {
            this->textCursorIndexArray[this->textArrayIndex] = this->textBoxMaxCharactersArray[this->textArrayIndex];
        }
        if (this->textCursorIndexArray[this->textArrayIndex] < 0) {
            this->textCursorIndexArray[this->textArrayIndex] = 0;
        }
        this->textContentLengthArray[this->textArrayIndex] = _tcslen(this->textArray[this->textArrayIndex]);
    }

}
}
