#include "../FontSizeClass.func.hpp"

#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Text {

#ifdef OPENSHC_CJK
    // The language versions break lines between any two characters, measured with the surface's device context
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00471D60
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00471D60
    int FontSizeClass::renderOrMeasureMultilineText(
        TCHAR* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk)
    {
        int const _textLength = _tcslen(text);
        int textWidth = this->getWidthOfText(text, _textLength);
        int lineStart = 0;
        int singleLineHeight = (this->lineHeight_0x14 * 38) >> 5;
        int _runYPos = yPos;
        int yLineOffset = singleLineHeight;
        int finalTextWidth = 0;
        BOOLEnum stopRenderingUnk = FALSE;
        if (DAT_TextManagerObject.lineHeightOverride) {
            // Match-driven: the extra uses put textWidth in the stack slot in front of lineStart, as in the original
            KEEP_ALIVE(textWidth, singleLineHeight = DAT_TextManagerObject.lineHeightOverride);
        }
        DAT_TextManagerObject.lastMultilineTextHeight = 0;
        if (_textLength <= 0) {
            return 0;
        }

        if (textWidth <= maxWidth) {
            DAT_TextManagerObject.lastMultilineTextHeight = singleLineHeight;
            if (modeUnk == 0) {
                this->renderText(text, _textLength, xPos, yPos, color, blendStrength);
                return textWidth;
            } else if (modeUnk == 1) {
                return yLineOffset;
            } else if (modeUnk == 2) {
                return textWidth;
            }
        }

        do {
            TCHAR line[128];
            this->selectSurfaceDC();
            int lineWidth = 0;
            int length = 0;
            TCHAR* character = text + lineStart;
            do {
                if (length + lineStart >= _textLength) {
                    break;
                }
                line[length] = *character;
                textWidth = lineWidth;
                lineWidth += this->getCharWidthInSurfaceDC(*character);
                if (lineWidth > maxWidth) {
                    break;
                }
                ++character;
            } while (++length < 127);
            this->releaseSurfaceDC();
            if (length < 1) {
                break;
            }
            line[length] = '\0';
            if (modeUnk == 0) {
                this->renderText(line, length, xPos, _runYPos, color, blendStrength);
            }
            if (textWidth > finalTextWidth) {
                finalTextWidth = textWidth;
            }
            _runYPos += singleLineHeight;
            yLineOffset += singleLineHeight;
            DAT_TextManagerObject.lastMultilineTextHeight += singleLineHeight;
            lineStart += length;
            if (DAT_TextManagerObject.isSingleLineMode) {
                stopRenderingUnk = TRUE;
            }
        } while (lineStart < _textLength && !stopRenderingUnk);
        if (modeUnk == 1) {
            return yLineOffset;
        }
        return finalTextWidth;
    }
#else
    // FUNCTION: STRONGHOLDCRUSADER 0x00472EF0
    int FontSizeClass::renderOrMeasureMultilineText(
        TCHAR* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk)
    {
        int _textLength = _tcslen(text);
        int textWidth = this->getWidthOfText(text, _textLength);

        int _runXPos = xPos;
        int _runYPos = yPos;
#ifdef UNICODE
        // the language versions declare the line height among the counters
        int _nextWordCutStartIndex = 0;
        int singleLineHeight = (this->lineHeight_0x14 * 38) >> 5;
        int writtenWords = 0;
        int yLineOffset = singleLineHeight;
        int finalTextWidth = 0;
        int maxXPosition = xPos + maxWidth;
        BOOLEnum stopRenderingUnk = FALSE;
        int whiteSpaceWidth = this->whiteSpaceWidth_0x1c;
#else
        int _nextWordCutStartIndex = 0;
        int writtenWords = 0;
        int finalTextWidth = 0;
        int maxXPosition = xPos + maxWidth;
        BOOLEnum stopRenderingUnk = FALSE;
        int singleLineHeight = (this->lineHeight_0x14 * 38) >> 5;
        int whiteSpaceWidth = this->whiteSpaceWidth_0x1c;
        int yLineOffset = singleLineHeight;
#endif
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
            TCHAR _wordReceiver[64];
            int _wordStartIndex;
            int wordLength = this->getWordStartingFromPos(
                text, _nextWordCutStartIndex, _wordReceiver, TCHAR_COUNT(sizeof(_wordReceiver)) - 1, &_wordStartIndex);
            if (!wordLength) {
                break;
            }
            _nextWordCutStartIndex += _wordStartIndex + wordLength;
            int _wordWidth = this->getWidthOfText(_wordReceiver, wordLength);
            if (_wordWidth > maxWidth) {
#ifdef UNICODE
                // the language versions measure and write the hyphen as multibyte text
                int charWidth = this->getMultiByteCharWidth('-');
#else
                int charWidth = this->getCharAdvanceWidth('-');
#endif

                int renderedChars = 0;
                do {
                    // from here on the variable holds the width left on the line, minus the hyphen's
                    _wordStartIndex = maxXPosition - charWidth - _runXPos;
                    int wordReceiverBufferLength = _tcslen(_wordReceiver) + 1;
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

#ifdef UNICODE
                    // the language versions write the piece before they measure it
                    if (modeUnk == 0) {
                        this->renderText(_wordReceiver, length, _runXPos, _runYPos, color, blendStrength);
                    }

                    _runXPos += this->getWidthOfText(_wordReceiver, length);
                    renderedChars += length;
#else
                    int measuredWordWidth = this->getWidthOfText(_wordReceiver, length);

                    if (modeUnk == 0) {
                        this->renderText(_wordReceiver, length, _runXPos, _runYPos, color, blendStrength);
                    }

                    renderedChars += length;
                    _runXPos += measuredWordWidth;
#endif

                    if (renderedChars >= wordLength) {
                        break;
                    }

                    if (modeUnk == 0) {
                        // "-"
                        this->renderText(S___005A2280, sizeof(char), _runXPos, _runYPos, color, blendStrength);
                    }

                    for (int i = 0; i < (int)TCHAR_COUNT(sizeof(_wordReceiver)); ++i) {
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
#endif

}
}
