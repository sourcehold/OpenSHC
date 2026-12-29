/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Text/UserTextHandler.hpp'
*/

#pragma once

#include "OpenSHC/Text/Enums/TextInputCapacity.hpp"
#include "OpenSHC/Text/TextArrayIndexTypeInt.hpp"

namespace OpenSHC {
namespace Text {

    using OpenSHC::Text::TextArrayIndexTypeInt;
    using OpenSHC::Text::Enums::TextInputCapacity;

#pragma pack(push, 1)

    // SIZE: 0x00001114
    class UserTextHandler {
    public:
        TextArrayIndexTypeInt textArrayIndex; // 0x00000000 length: 4
        dword isTextEntryActive; // 0x00000004 length: 4
        dword returnPressed; // 0x00000008 length: 4
        dword allowUserTextInput; // 0x0000000C length: 4
        int textArrayFontSizes[16]; // 0x00000010 length: 64
        int textBoxMaxCharactersArray[16]; // 0x00000050 length: 64
        int textContentLengthArray[16]; // 0x00000090 length: 64
        int textCursorIndexArray[16]; // 0x000000D0 length: 64
        int textBoxMaxTextWidthDimensionArray[16]; // 0x00000110 length: 64
        // wide in the language versions (UNICODE), which moves everything behind it
        TCHAR textArray[16][250]; // 0x00000150 length: 4000
        byte inputBuffer[30]; // 0x000010F0 length: 30
        undefined1 padding_0x110e[2]; // 0x0000110E length: 2
        int inputBufferIndex; // 0x00001110 length: 4

    private:
        UserTextHandler(UserTextHandler const&);
        void operator=(UserTextHandler const&);

    public:
        ~UserTextHandler();

        UserTextHandler();

        void resetToTextIndex(int textIndex);

        TCHAR* getCurrentText();

        TCHAR* getTextArrayPointer(int param_1);

        void setTextEntryAndUpdateCursor(int textIndex, TCHAR* text);

        int getCurrentFontSize();

        void handleReturnKey();

        void handleRightKey();

        void handleLeftKey();

        void resetCursorToStart();

        void moveCursorToEnd();

        void shiftTextLeftAtCursor(int param_1, int param_2);

        void shiftTextRightAtCursor(int param_1, int param_2);

        void handleCharacterIntoInputBuffer(int characterCode);

        int dequeueInputBufferChar();

        int getTextWidthUntilCurrentCursor();

        void handleBackspace();

        void clearTextAndCursor();

        void clearEntry(int param_1);

        void copyIntoTextArray(TCHAR const* param_1);

        TextInputCapacity isTextInputAtCapacity();

        void handleDeleteKey();

        void handleCharacterCode(ushort characterCode);
    };

#ifdef OPENSHC_LOCALIZED
    static_assert_cpp98_obj(sizeof(UserTextHandler) == 8372, UserTextHandler);
#else
    static_assert_cpp98_obj(sizeof(UserTextHandler) == 4372, UserTextHandler);
#endif

#pragma pack(pop)

} // namespace Text
} // namespace OpenSHC
