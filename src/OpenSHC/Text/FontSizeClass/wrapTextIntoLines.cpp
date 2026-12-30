// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../FontSizeClass.func.hpp"

#include "OpenSHC/OS.func.hpp"
#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

#ifdef OPENSHC_CJK
    // The language versions break lines between any two characters, measured with the surface's device context
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472020
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472020
    void FontSizeClass::wrapTextIntoLines(TCHAR* text, int allowedWidth)
    {
        int const _textLength = _tcslen(text);
        int const _textWidth = this->getWidthOfText(text, _textLength);
        int lineStart = 0;
        int lineIndex = 0;
        TCHAR* wrappedLine = DAT_TextManagerObject.wrappedLines[0];
        DAT_TextManagerObject.wrappedLineCount = 0;
        if (_textLength <= 0) {
            return;
        }
        if (_textWidth <= allowedWidth) {
            if (_textLength <= 127) {
                _tcscpy(DAT_TextManagerObject.wrappedLines[0], text);
                DAT_TextManagerObject.wrappedLineCount = 1;
            }
            return;
        }
        this->selectSurfaceDC();
        do {
            TCHAR line[128];
            int lineWidth = 0;
            int length = 0;
            TCHAR* character = text + lineStart;
            do {
                if (length + lineStart >= _textLength) {
                    break;
                }
                line[length] = *character;
                lineWidth += this->getCharWidthInSurfaceDC(*character);
                if (lineWidth >= allowedWidth) {
                    break;
                }
                ++character;
            } while (++length < 127);
            if (length < 1) {
                break;
            }
            line[length] = '\0';
            _tcscpy(wrappedLine, line);
            ++lineIndex;
            lineStart += length;
            wrappedLine += 128;
        } while (lineStart < _textLength);
        this->releaseSurfaceDC();
        DAT_TextManagerObject.wrappedLineCount = lineIndex + 1;
    }
#else
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469E70
    // FUNCTION: STRONGHOLDCRUSADER 0x00469C40
    void FontSizeClass::wrapTextIntoLines(TCHAR* text, int allowedWidth)
    {
        int const _textLength = _tcslen(text);
        int const _textWidth = this->getWidthOfText(text, _textLength);
        int currentIndexInLine = 0;
        int wordCutIndex = 0;
        int currentWidthOfLine = 0;
        int wordsInLine = 0;
        int const whiteSpaceWidth = this->whiteSpaceWidth_0x1c;
        int lineIndex = 0;

        DAT_TextManagerObject.wrappedLineCount = 0;
        if (_textLength <= 0) {
            return;
        }

        if (_textWidth <= allowedWidth && _textLength <= 127) {
            _tcscpy(DAT_TextManagerObject.wrappedLines[0], text);
            DAT_TextManagerObject.wrappedLineCount = 1;
        } else if (_textWidth > allowedWidth) {
            do {
                TCHAR _wordReceiver[64];
                int _wordStartIndex;
                int _wordLengthWithoutNull = this->getWordStartingFromPos(
                    text, wordCutIndex, _wordReceiver, TCHAR_COUNT(sizeof(_wordReceiver)) - 1, &_wordStartIndex);

                if (_wordLengthWithoutNull == 0)
                    break;

                wordCutIndex += _wordStartIndex + _wordLengthWithoutNull;
                int _wordWidth = this->getWidthOfText(_wordReceiver, _wordLengthWithoutNull);

                if (_wordWidth > allowedWidth) {
                    DAT_TextManagerObject.wrappedLineCount = 0;
                    return;
                }

                if (_wordWidth + currentWidthOfLine > allowedWidth && wordsInLine) {
                    DAT_TextManagerObject.wrappedLines[lineIndex][currentIndexInLine] = '\0';
                    ++lineIndex;

                    currentWidthOfLine = 0;
                    wordsInLine = 0;
                    if (32 <= lineIndex) {
                        lineIndex = 31;
                        break;
                    }
                    currentIndexInLine = 0;
                }

#ifdef UNICODE
                Global::PrintToDestination(&DAT_TextManagerObject.wrappedLines[lineIndex][currentIndexInLine],
                    TEXT(S__S_005A5A08), _wordReceiver);
#else
                OpenSHC::OS::_sprintf(
                    &DAT_TextManagerObject.wrappedLines[lineIndex][currentIndexInLine], s__s_005a5a08, _wordReceiver);
#endif

                ++wordsInLine;
                currentWidthOfLine += _wordWidth + whiteSpaceWidth; // printf adds "%s "
                currentIndexInLine += 1 + _wordLengthWithoutNull; // printf adds "%s "
            } while (wordCutIndex < _textLength);
            DAT_TextManagerObject.wrappedLines[lineIndex][currentIndexInLine] = '\0';
            DAT_TextManagerObject.wrappedLineCount = lineIndex + 1;
        }
    }
#endif

}
}
