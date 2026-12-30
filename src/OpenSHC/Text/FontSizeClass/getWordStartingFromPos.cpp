#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

    // The Chinese and Japanese versions have no copy of this (FontSizeClass.hpp); the Russian and Ukrainian ones cut
    // their wide text into words the same way
#ifndef OPENSHC_CJK
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469DC0
    // FUNCTION: STRONGHOLDCRUSADER 0x00469B90
    int FontSizeClass::getWordStartingFromPos(
        TCHAR* text, int startAndRunIndex, TCHAR* wordReceiver, int maxWordBufferSize, int* wordStartIndexOutPtr)
    {
        if (!text || !wordReceiver || text[startAndRunIndex] == '\0') {
            return 0;
        }

        if (DAT_TextManagerObject.isSingleLineMode) {
            *wordReceiver = text[startAndRunIndex];
            wordReceiver[1] = '\0';
            *wordStartIndexOutPtr = 0;
            return 1;
        }

        int wordStartIndex = -1;
        TCHAR _charHolder;
        do {
            _charHolder = text[startAndRunIndex];
            ++startAndRunIndex;
            ++wordStartIndex;
            if (_charHolder == '\0') {
                return 0;
            }
        } while (_charHolder == ' ');
        *wordStartIndexOutPtr = wordStartIndex;
        *wordReceiver = _charHolder;

        int wordIndexAndLength;
        for (wordIndexAndLength = 1; wordIndexAndLength < maxWordBufferSize; ++wordIndexAndLength) {
            TCHAR currentChar = text[startAndRunIndex];
            ++startAndRunIndex;
            if (currentChar == '\0' || currentChar == ' ') {
                break;
            }
            wordReceiver[wordIndexAndLength] = currentChar;
        }
        wordReceiver[wordIndexAndLength] = '\0';
        return wordIndexAndLength;
    }
#endif

}
}
