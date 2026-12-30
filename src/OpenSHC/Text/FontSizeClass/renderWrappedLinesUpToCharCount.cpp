#include "../FontSizeClass.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472180
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472180
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004735D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004733A0
    void FontSizeClass::renderWrappedLinesUpToCharCount(
        int lengthUnk, int otherBlendValueUnk, int xPos, int yPos, BGR24 color)
    {
        TCHAR strBuffer[128];

        int _runXPos = xPos;
        int _runYPos = yPos;

        int lineHeight = (this->lineHeight_0x14 * 38) >> 5;
        int blendValue = (otherBlendValueUnk * 32) / 100;

        if (1 > DAT_TextManagerObject.wrappedLineCount || DAT_TextManagerObject.wrappedLineCount > 32
            || lengthUnk < 1) {
            return;
        }

        if (DAT_TextManagerObject.wrappedLineCount == 1) {
            int lengthStr = _tcslen(DAT_TextManagerObject.wrappedLines[0]);
            if (1 <= lengthStr) {
                if (lengthUnk > lengthStr) {
                    this->renderText(DAT_TextManagerObject.wrappedLines[0], lengthStr, _runXPos, yPos, color, 0);
                } else {
                    if (0 < lengthUnk - 1) {
#ifdef UNICODE
                        // the language versions copy the wide line in a loop
                        for (int i = 0; i < lengthStr; ++i) {
                            strBuffer[i] = DAT_TextManagerObject.wrappedLines[0][i];
                        }
#else
                        OpenSHC::OS::_memcpy(
                            strBuffer, DAT_TextManagerObject.wrappedLines[0], TCHAR_BYTES(lengthStr));
#endif
                        strBuffer[lengthUnk - 1] = '\0';
                        this->renderText(strBuffer, lengthUnk - 1, _runXPos, yPos, color, 0);
                        _runXPos = this->getWidthOfText(strBuffer, lengthUnk - 1);
                        _runXPos += xPos;
                    }
                    strBuffer[0] = DAT_TextManagerObject.wrappedLines[0][lengthUnk - 1];
                    strBuffer[1] = '\0';
                    this->renderText(strBuffer, 1, _runXPos, yPos, color, blendValue);
                }
            }
        } else {
            for (int _index = 0; _index < (int)DAT_TextManagerObject.wrappedLineCount; ++_index) {
                int lengthStr = _tcslen(DAT_TextManagerObject.wrappedLines[_index]);
                if (lengthStr < 1) {
                    break;
                }

                if (lengthUnk > lengthStr) {
                    this->renderText(DAT_TextManagerObject.wrappedLines[_index], lengthStr, xPos, _runYPos, color, 0);
                    _runYPos += lineHeight;
                    lengthUnk -= lengthStr;
                    continue;
                }

                if (0 < lengthUnk - 1) {
#ifdef UNICODE
                    // the language versions copy the wide line in a loop
                    for (int i = 0; i < lengthStr; ++i) {
                        strBuffer[i] = DAT_TextManagerObject.wrappedLines[_index][i];
                    }
#else
                    OpenSHC::OS::_memcpy(
                        strBuffer, DAT_TextManagerObject.wrappedLines[_index], TCHAR_BYTES(lengthStr));
#endif
                    strBuffer[lengthUnk - 1] = '\0';
                    this->renderText(strBuffer, lengthUnk - 1, xPos, _runYPos, color, 0);
                    _runXPos = this->getWidthOfText(strBuffer, lengthUnk - 1);
                    _runXPos += xPos;
                }
                strBuffer[0] = DAT_TextManagerObject.wrappedLines[_index][lengthUnk - 1];
                strBuffer[1] = '\0';
                this->renderText(strBuffer, 1, _runXPos, _runYPos, color, blendValue);
                break;
            }
        }
    }
}
}
