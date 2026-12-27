#include "../FontSizeClass.func.hpp"

#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473120
    // FUNCTION: STRONGHOLDCRUSADER 0x00472EF0
    int FontSizeClass::renderOrMeasureMultilineText(
        char* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk)
    {
        int _textLength = strlen(text);
        int textWidth = this->getWidthOfText(text, _textLength);

        int _runXPos = xPos;
        int _runYPos = yPos;
        int _nextWordCutStartIndex = 0;
        int writtenWords = 0;
        int finalTextWidth = 0;
        int maxXPosition = xPos + maxWidth;
        BOOLEnum stopRenderingUnk = FALSE;
        int singleLineHeight = (this->lineHeight_0x14 * 38) >> 5;
        int whiteSpaceWidth = this->whiteSpaceWidth_0x1c;
        int yLineOffset = singleLineHeight;
        if (DAT_TextManagerObject.lineHeightOverride) {
            singleLineHeight = DAT_TextManagerObject.lineHeightOverride;
        }
        if (DAT_TextManagerObject.isSingleLineMode) {
            whiteSpaceWidth = 0;
        }
        DAT_TextManagerObject.lastMultilineTextHeight = 0;
        if (_textLength <= 0) {
            return 0;
        }

        if (textWidth <= maxWidth) {
            DAT_TextManagerObject.lastMultilineTextHeight += singleLineHeight;
            if (modeUnk == 0) {
                this->renderText(text, _textLength, _runXPos, _runYPos, color, blendStrength);
                return textWidth;
            } else if (modeUnk == 1) {
                return yLineOffset;
            } else if (modeUnk == 2) {
                return textWidth;
            }
        }

        do {
            char _wordReceiver[64];
            int _wordStartIndex;
            int wordLength = this->getWordStartingFromPos(
                text, _nextWordCutStartIndex, _wordReceiver, sizeof(_wordReceiver) - 1, &_wordStartIndex);
            if (!wordLength) {
                break;
            }
            _nextWordCutStartIndex += _wordStartIndex + wordLength;
            int _wordWidth = this->getWidthOfText(_wordReceiver, wordLength);
            if (_wordWidth > maxWidth) {
                int charWidth = this->getCharAdvanceWidth('-');

                int renderedChars = 0;
                do {
                    // from here on the variable holds the width left on the line, minus the hyphen's
                    _wordStartIndex = maxXPosition - charWidth - _runXPos;
                    int wordReceiverBufferLength = strlen(_wordReceiver) + 1;
                    int length = 1;
                    for (; length < wordReceiverBufferLength; ++length) {
                        if (this->getWidthOfText(_wordReceiver, length) > _wordStartIndex) {
                            break;
                        }
                    }
                    --length;

                    if (length < 1) {
                        if (writtenWords == 0) {
                            break;
                        }

                        // match-driven: the same line break as at the end of the loop. With one shared copy the locals
                        // get other registers and stack slots.
                        if (_runXPos - xPos > finalTextWidth) {
                            finalTextWidth = _runXPos - xPos;
                        }
                        _runXPos = xPos;

                        _runYPos += singleLineHeight;
                        yLineOffset += singleLineHeight;
                        writtenWords = 0;

                        if (DAT_TextManagerObject.isSingleLineMode) {
                            stopRenderingUnk = TRUE;
                        }
                        continue;
                    }

                    int measuredWordWidth = this->getWidthOfText(_wordReceiver, length);

                    if (modeUnk == 0) {
                        this->renderText(_wordReceiver, length, _runXPos, _runYPos, color, blendStrength);
                    }

                    renderedChars += length;
                    _runXPos += measuredWordWidth;

                    if (renderedChars >= wordLength) {
                        break;
                    }

                    if (modeUnk == 0) {
                        // "-"
                        this->renderText(s___005a2280, sizeof(char), _runXPos, _runYPos, color, blendStrength);
                    }

                    for (int i = 0; i < (int)sizeof(_wordReceiver); ++i) {
                        _wordReceiver[i] = _wordReceiver[length + i];
                        if (_wordReceiver[i] == '\0') {
                            break;
                        }
                    }

                    if (_runXPos - xPos > finalTextWidth) {
                        finalTextWidth = _runXPos - xPos;
                    }
                    _runXPos = xPos;

                    _runYPos += singleLineHeight;
                    yLineOffset += singleLineHeight;
                    writtenWords = 0;

                    if (DAT_TextManagerObject.isSingleLineMode) {
                        stopRenderingUnk = TRUE;
                    }
                } while (renderedChars < wordLength && !stopRenderingUnk);
                ++writtenWords;
                _runXPos += whiteSpaceWidth;
                continue;
            }

            if (_wordWidth + _runXPos > maxXPosition && writtenWords != 0) {
                if (_runXPos - xPos > finalTextWidth) {
                    finalTextWidth = _runXPos - xPos;
                }
                _runXPos = xPos;

                _runYPos += singleLineHeight;
                yLineOffset += singleLineHeight;
                writtenWords = 0;

                DAT_TextManagerObject.lastMultilineTextHeight += singleLineHeight;
                if (DAT_TextManagerObject.isSingleLineMode) {
                    break;
                }
            }

            if (modeUnk == 0) {
                this->renderText(_wordReceiver, wordLength, _runXPos, _runYPos, color, blendStrength);
            }

            ++writtenWords;
            _runXPos += _wordWidth + whiteSpaceWidth;
        } while (_nextWordCutStartIndex < _textLength && !stopRenderingUnk);

        if (_runXPos - xPos > finalTextWidth) {
            finalTextWidth = _runXPos - xPos;
        }

        if (writtenWords != 0) {
            DAT_TextManagerObject.lastMultilineTextHeight += singleLineHeight;
        }

        if (modeUnk == 1) {
            if (writtenWords == 0) {
                yLineOffset -= singleLineHeight;
            }
            return yLineOffset;
        }
        return finalTextWidth;
    }

}
}
