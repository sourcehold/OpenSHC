#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x00472EF0
    int FontSizeClass::renderOrMeasureMultilineText(
        char* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk)
    {
        int _textLength = strlen(text);
        int _widthOfWholeText = this->getWidthOfText(text, _textLength);

        // the order of these decides which registers hold what after getWidthOfText (measured with the FontSizeClass
        // functions in the same translation unit, as in the original)
        int _nextWordCutStartIndex = 0;
        int _wordWidth = 0;
        int _runYPos = yPos;
        int maxXPosition = xPos + maxWidth;
        int finalTextWidth = 0;
        int whiteSpaceWidth = this->whiteSpaceWidth_0x1c;
        int singleLineHeight = (this->lineHeight_0x14 * 38) >> 5;
        int yLineOffset = singleLineHeight;
        BOOLEnum stopRenderingUnk = FALSE;
        int writtenWords = 0;
        int _runXPos = xPos;

        int alternateLineHeight = DAT_TextManagerObject.lineHeightOverride;
        if (alternateLineHeight) {
            singleLineHeight = alternateLineHeight;
        }

        if (DAT_TextManagerObject.isSingleLineMode) {
            whiteSpaceWidth = 0;
        }

        DAT_TextManagerObject.lastMultilineTextHeight = 0;
        if (_textLength <= 0) {
            return 0;
        }

        if (_widthOfWholeText <= maxWidth) {
            DAT_TextManagerObject.lastMultilineTextHeight += singleLineHeight;
            if (modeUnk == 0) {
                this->renderText(text, _textLength, _runXPos, _runYPos, color, blendStrength);
                return _widthOfWholeText;
            } else if (modeUnk == 1) {
                return yLineOffset;
            } else if (modeUnk == 2) {
                return _widthOfWholeText;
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
                    int remainingWidth = maxXPosition - charWidth - _runXPos;
                    // the original also writes the remaining width to the word start slot (never read again);
                    // without this store `this` and _runXPos trade their registers
                    _wordStartIndex = remainingWidth;
                    int wordReceiverBufferLength = strlen(_wordReceiver) + 1;
                    int length = 1;
                    for (; length < wordReceiverBufferLength; ++length) {
                        if (this->getWidthOfText(_wordReceiver, length) > remainingWidth) {
                            break;
                        }
                    }
                    --length;

                    if (length < 1) {
                        if (writtenWords == 0) {
                            break;
                        }
                    } else {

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
                            this->renderText("-", sizeof(char), _runXPos, _runYPos, color, blendStrength);
                        }

                        for (int i = 0; i < (int)sizeof(_wordReceiver); ++i) {
                            _wordReceiver[i] = _wordReceiver[length + i];
                            if (_wordReceiver[i] == '\0') {
                                break;
                            }
                        }
                    }

                    int possibleWidth = _runXPos - xPos;
                    if (possibleWidth > finalTextWidth) {
                        finalTextWidth = possibleWidth;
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
                int possibleWidth = _runXPos - xPos;
                if (possibleWidth > finalTextWidth) {
                    finalTextWidth = possibleWidth;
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

        int possibleWidth = _runXPos - xPos;
        if (possibleWidth > finalTextWidth) {
            finalTextWidth = possibleWidth;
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
