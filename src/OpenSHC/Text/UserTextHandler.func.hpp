/**
  path: 'OpenSHC/Text/UserTextHandler.func.hpp'
*/

#include "OpenSHC/Text/Enums/TextInputCapacity.hpp"
#include "OpenSHC/Text/UserTextHandler.hpp"
namespace OpenSHC {
namespace Text {
    namespace UserTextHandler_Func {

        using OpenSHC::Text::Enums::TextInputCapacity;

        // Constructor

        MACRO_FUNCTION_RESOLVER(UserTextHandler* (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x004694A0,
            &UserTextHandler::Constructor_UserTextHandler)
        Constructor_UserTextHandler;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(int), false, Address::SHC_3BB0A8C1_0x00469790, &UserTextHandler::resetToTextIndex)
        resetToTextIndex;

        MACRO_FUNCTION_RESOLVER(
            char* (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x004697C0, &UserTextHandler::getCurrentText)
        getCurrentText;

        MACRO_FUNCTION_RESOLVER(char* (UserTextHandler::*)(int), false, Address::SHC_3BB0A8C1_0x004697E0,
            &UserTextHandler::getTextArrayPointer)
        getTextArrayPointer;

        MACRO_FUNCTION_RESOLVER(void (UserTextHandler::*)(int, char*), false, Address::SHC_3BB0A8C1_0x00469800,
            &UserTextHandler::setTextEntryAndUpdateCursor)
        setTextEntryAndUpdateCursor;

        MACRO_FUNCTION_RESOLVER(
            int (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x00469860, &UserTextHandler::getCurrentFontSize)
        getCurrentFontSize;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x00469870, &UserTextHandler::handleReturnKey)
        handleReturnKey;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x00469880, &UserTextHandler::handleRightKey)
        handleRightKey;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x004698A0, &UserTextHandler::handleLeftKey)
        handleLeftKey;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x004698C0, &UserTextHandler::resetCursorToStart)
        resetCursorToStart;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x004698D0, &UserTextHandler::moveCursorToEnd)
        moveCursorToEnd;

        MACRO_FUNCTION_RESOLVER(void (UserTextHandler::*)(int, int), false, Address::SHC_3BB0A8C1_0x004698F0,
            &UserTextHandler::shiftTextLeftAtCursor)
        shiftTextLeftAtCursor;

        MACRO_FUNCTION_RESOLVER(void (UserTextHandler::*)(int, int), false, Address::SHC_3BB0A8C1_0x00469930,
            &UserTextHandler::shiftTextRightAtCursor)
        shiftTextRightAtCursor;

        MACRO_FUNCTION_RESOLVER(void (UserTextHandler::*)(int), false, Address::SHC_3BB0A8C1_0x00469980,
            &UserTextHandler::handleCharacterIntoInputBuffer)
        handleCharacterIntoInputBuffer;

        MACRO_FUNCTION_RESOLVER(int (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x004699E0,
            &UserTextHandler::dequeueInputBufferChar)
        dequeueInputBufferChar;

        MACRO_FUNCTION_RESOLVER(int (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x00471570,
            &UserTextHandler::getTextWidthUntilCurrentCursor)
        getTextWidthUntilCurrentCursor;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x004715A0, &UserTextHandler::handleBackspace)
        handleBackspace;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x00472B90, &UserTextHandler::clearTextAndCursor)
        clearTextAndCursor;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(int), false, Address::SHC_3BB0A8C1_0x00472BE0, &UserTextHandler::clearEntry)
        clearEntry;

        MACRO_FUNCTION_RESOLVER(void (UserTextHandler::*)(char const*), false, Address::SHC_3BB0A8C1_0x00472C30,
            &UserTextHandler::copyIntoTextArray)
        copyIntoTextArray;

        MACRO_FUNCTION_RESOLVER(TextInputCapacity (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x00472CB0,
            &UserTextHandler::isTextInputAtCapacity)
        isTextInputAtCapacity;

        MACRO_FUNCTION_RESOLVER(
            void (UserTextHandler::*)(), false, Address::SHC_3BB0A8C1_0x00472D00, &UserTextHandler::handleDeleteKey)
        handleDeleteKey;

        MACRO_FUNCTION_RESOLVER(void (UserTextHandler::*)(ushort), false, Address::SHC_3BB0A8C1_0x00474110,
            &UserTextHandler::handleCharacterCode)
        handleCharacterCode;

    } // namespace UserTextHandler_Func
} // namespace Text
} // namespace OpenSHC
