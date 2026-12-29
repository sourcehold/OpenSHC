// disable deprecation warnings for wcscpy and wcscat
#pragma warning(disable : 4996)

#include "../TextEditorState.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/Enums/HelpTextPicturePositionToken.hpp"
#include "OpenSHC/wstring-literals.hpp"

#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/DAT_00df3348.hpp"
#include "OpenSHC/Globals/DAT_00df334c.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

// useAlternateHelpTab is only set for the map description editor, whose text has a cursor: activeHelpHotspotIndex is
// its position, cursorLineMove is -1 / 1 for the up / down key, the drawLine calls draw it

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
namespace OpenSHC {
namespace Text {

    union TextMemUnion {
        int value;
        wchar_t* text;
        HelpTextToken helpToken;
        Enums::HelpTextPicturePositionToken picturePositionToken;
    };

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045FFC0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045FDC0
    int TextEditorState::processHelpRichTextTokens(int interactionModeUnk)
    {
        wchar_t wideTextBuffer[100];

        int centeringXOffset;
        int i;
        int wordLength;

        int currentLinkId = -1;
        int textMemIndex = 0;
        FontSizeClass* currentFontClass = DAT_TextManagerObject.fontSizeClassArray + 17;
        int currentFontLineHeight = currentFontClass->lineHeight_0x14;
        BOOL lineHasGlyphsUnk = FALSE;
        BGR24 color = Rendering::Colors::COL_CCFAFF;
        BGR24 linkColor = 0x8bcf84;
        int imageCount = -1;
        BOOL centreActive = FALSE;
        BOOL centerCurrentLine = FALSE;
        int lineStartY = 0;
        int lineEndY = 0;
        int currentHotspotIndex = 0;
        int previousHotspotIndex = 0;
        int hotspotIndexOffset = 0;
        BOOL hotspotHandled = FALSE;
        int hotspotStepCountUnk = -10000;
        if (this->helpDialogVariant == 2 || this->isCustomTextMode) {
            color = Rendering::Colors::COL_C2F0EB;
        }
        if (!this->isTextHelpDialogMode) {
            return 1;
        }
        this->hoveredTextIndex = -1;
        this->currentLinkId = -1;
        if (this->cursorLineMove) {
            DAT_00df334c = 1;
        }
        if (this->activeHelpHotspotIndex < 0) {
            this->activeHelpHotspotIndex = 0;
        }
        if (this->activeHelpHotspotIndex > this->customHelpTextLength) {
            this->activeHelpHotspotIndex = this->customHelpTextLength;
        }
        int lineY = -1;
        int leftPosition;
        do {
            leftPosition = this->lineLayoutTable[++lineY].leftBorder;
        } while (leftPosition == -1);

        bool abortProcessing;
        do {
            abortProcessing = false;

            TextMemUnion textToRender;
            int tokenStartIndex;
            BGR24 charColor;
            // false if text debug view token handled (this->helpDialogSubMode == 1), maybe related to input?
            BOOL isPlainTextTokenUnk;

            charColor = color;
            isPlainTextTokenUnk = TRUE;
            if (0 <= currentLinkId) {
                charColor = linkColor;
            }
            tokenStartIndex = textMemIndex;
            textToRender.value = this->getWideCharOrWideCharPointer(&textMemIndex);
            if (this->useAlternateHelpTab && textToRender.value < L' '
                && textToRender.helpToken != Enums::HTT_NEWPARAGRAPH) {
                if (tokenStartIndex == this->activeHelpHotspotIndex) {
                    lineStartY = lineY;
                    lineEndY = lineY + currentFontLineHeight;
                    if (interactionModeUnk == 1) {
                        int xModify = 0;
                        if (centerCurrentLine) {
                            xModify = this->lineLayoutTable[lineY].widthForCentering / 2;
                        }
                        hotspotIndexOffset = tokenStartIndex - currentHotspotIndex;
                        if (this->cursorLineMove < 0) {
                            this->activeHelpHotspotIndex = previousHotspotIndex + DAT_00df3348;
                            if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                            }
                            this->cursorLineMove = 0;
                        }
                        hotspotStepCountUnk = 0;
                        int xPos = this->dialogContentX + xModify;
                        int yPos = this->dialogContentY - this->helpContentScrollOffsetY;
                        DAT_PencilRenderCore.drawLine(xPos + leftPosition - 1, yPos + lineY - 1,
                            xPos + leftPosition - 1, yPos + lineEndY + 1, COL_DARK_LIME.shortValue);
                        xPos = this->dialogContentX + xModify;
                        yPos = this->dialogContentY - this->helpContentScrollOffsetY;
                        DAT_PencilRenderCore.drawLine(xPos + leftPosition, yPos + lineY - 1, xPos + leftPosition,
                            yPos + lineEndY + 1, COL_DARK_LIME.shortValue);
                        hotspotHandled = TRUE;
                    }
                }
            }
            switch (textToRender.helpToken) {
            case Enums::HTT_PIC: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    // Match-driven: the debug view arms from PIC to INCLUDE are written as if / else without a `break`
                    // in the debug part, and SOUND leaves through a `break` of its own behind the TAB arm
                    // (`soundDone`). That decides the order in which MSVC merges their common tails (STRING keeps the
                    // print tail, as in the original) and where the text code after the switch is laid out
                    // (tools/compiler-internals/tailmerge_probe.py).
                    Global::PrintToDestination(wideTextBuffer, u__PIC__d__S__005a583c,
                        this->helpTextBuffer[textMemIndex], this->graphicFileNames[this->helpTextBuffer[textMemIndex]]);
                    ++textMemIndex;
                    Enums::HelpTextPicturePositionToken positionToken
                        = (Enums::HelpTextPicturePositionToken)this->helpTextBuffer[textMemIndex];
                    switch (positionToken) {
                    case Enums::HTPPT_LEFT:
                        wcscat(wideTextBuffer, u_LEFT__005a5494);
                        break;
                    case Enums::HTPPT_RIGHT:
                        wcscat(wideTextBuffer, u_RIGHT__005a5484);
                        break;
                    case Enums::HTPPT_CENTRE:
                        wcscat(wideTextBuffer, u_CENTRE__005a5474);
                        break;
                    case Enums::HTPPT_HERE:
                        wcscat(wideTextBuffer, u_HERE__005a5468);
                        break;
                    }
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                } else {
                    ++imageCount;

                    bool validImageIndex = false;
                    int imageIndex;
                    if (interactionModeUnk == 1 && this->helpTextBuffer[textMemIndex + 1] == Enums::HTPPT_HERE) {
                        imageIndex = this->helpTextBuffer[textMemIndex];
                        validImageIndex = true;
                    } else if (!interactionModeUnk
                        && (imageCount == this->imageHotspotCount
                            || this->helpTextBuffer[textMemIndex + 1] == Enums::HTPPT_HERE)) {
                        imageIndex = this->helpTextBuffer[textMemIndex];
                        if (imageCount == this->imageHotspotCount) {
                            this->imageHotspotTable[this->imageHotspotCount].yPos = lineY + 25;
                            this->imageHotspotTable[this->imageHotspotCount].imageIndex = imageIndex;
                            this->imageHotspotTable[this->imageHotspotCount].linkId = currentLinkId;
                        }
                        validImageIndex = true;
                    }
                    if (validImageIndex) {
                        ++textMemIndex;
                        Enums::HelpTextPicturePositionToken positionToken
                            = (Enums::HelpTextPicturePositionToken)this->helpTextBuffer[textMemIndex];
                        int imageWidth = DAT_TextureRenderCoreObject.loadedGfxArray[99 - imageIndex].width;
                        int imageHeight = DAT_TextureRenderCoreObject.loadedGfxArray[99 - imageIndex].height;
                        switch (positionToken) {
                        case Enums::HTPPT_LEFT: {
                            this->imageHotspotTable[this->imageHotspotCount].xPos
                                = this->lineLayoutTable[lineY].leftBorder;
                            int newLeftBorder = this->lineLayoutTable[lineY].leftBorder + 25 + imageWidth;
                            for (int i = 0; i < imageHeight + 50; ++i) {
                                this->lineLayoutTable[lineY + i].leftBorder = newLeftBorder;
                            }
                            break;
                        }
                        case Enums::HTPPT_RIGHT: {
                            this->imageHotspotTable[this->imageHotspotCount].xPos
                                = this->lineLayoutTable[lineY].rightBorder - imageWidth;
                            int newRightBorder = this->lineLayoutTable[lineY].rightBorder - imageWidth - 25;
                            for (int i = 0; i < imageHeight + 50; ++i) {
                                this->lineLayoutTable[lineY + i].rightBorder = newRightBorder;
                            }
                            break;
                        }
                        case Enums::HTPPT_CENTRE:
                            this->imageHotspotTable[this->imageHotspotCount].xPos
                                = (this->dialogContentWidth - imageWidth) / 2;
                            for (int i = 0; i < imageHeight + 50; ++i) {
                                this->lineLayoutTable[lineY + i].leftBorder = -1;
                            }
                            break;
                        case Enums::HTPPT_HERE: {
                            int const hereWidth = imageWidth + 3;
                            if (hereWidth + leftPosition > this->lineLayoutTable[lineY].rightBorder) {
                                lineHasGlyphsUnk = FALSE;
                                if (centerCurrentLine) {
                                    this->lineLayoutTable[lineY].widthForCentering
                                        = this->lineLayoutTable[lineY].rightBorder - leftPosition;
                                    centerCurrentLine = centreActive;
                                }
                                do {
                                    lineY += currentFontLineHeight + 1;
                                    do {
                                        leftPosition = this->lineLayoutTable[++lineY].leftBorder;
                                    } while (leftPosition == -1);
                                } while (leftPosition + hereWidth > this->lineLayoutTable[lineY].rightBorder);
                                if (this->useAlternateHelpTab && interactionModeUnk == 1) {
                                    previousHotspotIndex = currentHotspotIndex;
                                    currentHotspotIndex = tokenStartIndex;
                                    ++hotspotStepCountUnk;
                                    if (0 < this->cursorLineMove && 2 <= hotspotStepCountUnk) {
                                        hotspotStepCountUnk = -10000;
                                        this->activeHelpHotspotIndex = previousHotspotIndex + hotspotIndexOffset;
                                        if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                            this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                                        }
                                        this->cursorLineMove = 0;
                                    }
                                }
                                currentFontLineHeight = currentFontClass->lineHeight_0x14;
                            }
                            if (imageHeight > currentFontLineHeight) {
                                currentFontLineHeight = imageHeight;
                            }
                            leftPosition += hereWidth;
                            if (interactionModeUnk != 1 && imageCount == this->imageHotspotCount) {
                                this->imageHotspotTable[this->imageHotspotCount].xPos = leftPosition - hereWidth;
                                this->imageHotspotTable[this->imageHotspotCount].yPos = lineY;
                                ++this->imageHotspotCount;
                            }
                            break;
                        }
                        }
                        textMemIndex += 2;
                        if (positionToken != Enums::HTPPT_HERE && !interactionModeUnk) {
                            ++this->imageHotspotCount;
                            // Match-driven: two tests that fall away (three identical arms); the read of lineEndY gives
                            // it one more stack slot reference (only the first test counts), see the end case below
                            if (lineEndY > 12345678) {
                                DAT_TextManagerObject.helpTextLinkActive = FALSE;
                            } else if (hotspotStepCountUnk > 87654321) {
                                DAT_TextManagerObject.helpTextLinkActive = FALSE;
                            } else {
                                DAT_TextManagerObject.helpTextLinkActive = FALSE;
                            }
                            abortProcessing = true;
                        }
                    } else {
                        textMemIndex += 3;
                    }
                }
                break;
            }
            case Enums::HTT_FONT: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    Global::PrintToDestination(
                        wideTextBuffer, u__FONT__d__005a5454, this->helpTextBuffer[textMemIndex]);
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                } else {
                    int fontSize = this->helpTextBuffer[textMemIndex];
                    if (fontSize < 15) {
                        fontSize += 5;
                    }
                    textMemIndex += 2;
                    currentFontClass = &DAT_TextManagerObject.fontSizeClassArray[fontSize];
                    if (currentFontClass->lineHeight_0x14 > currentFontLineHeight || !lineHasGlyphsUnk) {
                        currentFontLineHeight = currentFontClass->lineHeight_0x14;
                    }
                }
                break;
            }
            case Enums::HTT_COLOUR: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    Global::PrintToDestination(wideTextBuffer, u__COLOUR__S__005a5824,
                        DAT_UserHelpDefinedData.helpColors[this->helpTextBuffer[textMemIndex]].name_0x0);
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                } else {
                    if (interactionModeUnk == 1) {
                        int const colorIndex = this->helpTextBuffer[textMemIndex];

                        uint colorRed;
                        uint colorGreen;
                        uint colorBlue;
                        if (this->helpDialogVariant == 2 && colorIndex == 1) {
                            colorRed = 215;
                            colorGreen = 210;
                            colorBlue = 164;
                        } else {
                            colorRed = DAT_UserHelpDefinedData.helpColors[colorIndex].r_0x4;
                            colorGreen = DAT_UserHelpDefinedData.helpColors[colorIndex].g_0x8;
                            colorBlue = DAT_UserHelpDefinedData.helpColors[colorIndex].b_0xc;
                        }
                        textMemIndex += 2;
                        color = RGB(colorRed, colorGreen, colorBlue);
                    } else {
                        textMemIndex += 2;
                    }
                }
                break;
            }
            case Enums::HTT_LINKCOLOUR: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    Global::PrintToDestination(wideTextBuffer, u__LINKCOLOUR__S__005a5804,
                        DAT_UserHelpDefinedData.helpColors[this->helpTextBuffer[textMemIndex]].name_0x0);
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                } else {
                    if (interactionModeUnk == 1) {
                        int const colorIndex = this->helpTextBuffer[textMemIndex];
                        textMemIndex += 2;
                        linkColor = RGB(DAT_UserHelpDefinedData.helpColors[colorIndex].r_0x4,
                            DAT_UserHelpDefinedData.helpColors[colorIndex].g_0x8,
                            DAT_UserHelpDefinedData.helpColors[colorIndex].b_0xc);
                    } else {
                        textMemIndex += 2;
                    }
                }
                break;
            }
            case Enums::HTT_LINK: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    Global::PrintToDestination(wideTextBuffer, u__LINK_S__005a57ec,
                        DAT_UserHelpDefinedData.HelpSections[this->helpTextBuffer[textMemIndex]]);
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                } else {
                    currentLinkId = this->helpTextBuffer[textMemIndex];
                    if (interactionModeUnk == 1) {
                        DAT_TextManagerObject.helpTextLinkActive = TRUE;
                    }
                    textMemIndex += 2;
                }
                break;
            }
            case Enums::HTT_INCLUDE: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    Global::PrintToDestination(wideTextBuffer, u__INCLUDE_S__005a57cc,
                        DAT_UserHelpDefinedData.HelpSections[this->helpTextBuffer[textMemIndex]]);
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                } else {
                    textMemIndex += 2;
                }
                break;
            }
            case Enums::HTT_SOUND: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    Global::PrintToDestination(
                        wideTextBuffer, u__SOUND_S__005a57b0, this->soundFileNames[this->helpTextBuffer[textMemIndex]]);
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                    // match-driven: this jump has to follow the `break`s of the STRING and CENTRE arms in the list of
                    // jumps to the code after the switch, see the comment in the PIC arm
                    goto soundDone;
                }
                if (interactionModeUnk == 1) {
                    int const visibleY = lineY - this->helpContentScrollOffsetY;
                    if (0 <= visibleY && visibleY < this->dialogContentHeight
                        && !this->soundFilePlayedFlags[this->helpTextBuffer[textMemIndex]]) {
                        this->soundFilePlayedFlags[this->helpTextBuffer[textMemIndex]] = 1;
                    }
                }
                textMemIndex += 2;
                break;
            }
            case Enums::HTT_ENDLINK: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    wcscpy(wideTextBuffer, u__LINK__005a53d4);
                    textToRender.text = wideTextBuffer;
                    break;
                }
                currentLinkId = -1;
                if (interactionModeUnk == 1) {
                    DAT_TextManagerObject.helpTextLinkActive = FALSE;
                }
                break;
            }
            case Enums::HTT_STRING: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    Global::PrintToDestination(
                        wideTextBuffer, u__STRING__d__005a5358, this->helpTextBuffer[textMemIndex]);
                    textMemIndex += 2;
                    textToRender.text = wideTextBuffer;
                    break;
                }
                textMemIndex += 2;
                break;
            }
            case Enums::HTT_CENTRE: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    wcscpy(wideTextBuffer, u__CENTRE__005a539c);
                    textToRender.text = wideTextBuffer;
                    break;
                }
                centreActive = TRUE;
                centerCurrentLine = TRUE;
                break;
            }
            case Enums::HTT_ENDCENTRE: {
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    wcscpy(wideTextBuffer, u__CENTRE__005a5388);
                    textToRender.text = wideTextBuffer;
                    break;
                }
                centreActive = FALSE;
                break;
            }
            case Enums::HTT_NEWPARAGRAPH: {
                if (centerCurrentLine) {
                    this->lineLayoutTable[lineY].widthForCentering
                        = this->lineLayoutTable[lineY].rightBorder - leftPosition;
                    centerCurrentLine = centreActive;
                }
                if (this->useAlternateHelpTab && tokenStartIndex == this->activeHelpHotspotIndex) {
                    lineStartY = lineY;
                    lineEndY = currentFontLineHeight + lineY;
                    if (interactionModeUnk == 1) {
                        int xModify = 0;
                        if (centerCurrentLine) {
                            xModify = this->lineLayoutTable[lineY].widthForCentering / 2;
                        }
                        // a reference: with a local copy of the value the terms are added in another order
                        int const& contentX = this->dialogContentX;
                        int yPos = this->dialogContentY - this->helpContentScrollOffsetY;
                        DAT_PencilRenderCore.drawLine(contentX + xModify + leftPosition - 1, yPos + lineStartY - 1,
                            contentX + xModify + leftPosition - 1, yPos + lineEndY + 1, COL_DARK_LIME.shortValue);
                        yPos = this->dialogContentY - this->helpContentScrollOffsetY;
                        DAT_PencilRenderCore.drawLine(contentX + xModify + leftPosition, yPos + lineStartY - 1,
                            contentX + xModify + leftPosition, yPos + lineEndY + 1, COL_DARK_LIME.shortValue);
                        hotspotHandled = TRUE;
                    }
                }
                lineHasGlyphsUnk = FALSE;
                lineY += 3 + currentFontLineHeight;
                do {
                    leftPosition = this->lineLayoutTable[++lineY].leftBorder;
                } while (leftPosition == -1);
                currentFontLineHeight = currentFontClass->lineHeight_0x14;

                if (this->useAlternateHelpTab) {
                    previousHotspotIndex = currentHotspotIndex;
                    currentHotspotIndex = tokenStartIndex;
                    if (interactionModeUnk == 1) {
                        ++hotspotStepCountUnk;
                        if (0 < this->cursorLineMove && 2 <= hotspotStepCountUnk) {
                            hotspotStepCountUnk = -10000;
                            this->activeHelpHotspotIndex = hotspotIndexOffset + previousHotspotIndex;
                            if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                            }
                            this->cursorLineMove = 0;
                        }
                    }
                    if (currentHotspotIndex == this->activeHelpHotspotIndex && interactionModeUnk == 1) {
                        hotspotIndexOffset = 0;
                        if (this->cursorLineMove < 0) {
                            this->activeHelpHotspotIndex = DAT_00df3348 + previousHotspotIndex;
                            if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                            }
                            this->cursorLineMove = 0;
                        }
                        hotspotStepCountUnk = 0;
                    }
                }
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    wcscpy(wideTextBuffer, u__NEWPARAGRAPH__005a5790);
                    textToRender.text = wideTextBuffer;
                    break;
                }
                break;
            }
            case Enums::HTT_TAB: { // 30 pixels wide
                if (this->helpDialogSubMode == 1) {
                    charColor = 255;
                    isPlainTextTokenUnk = FALSE;
                    wcscpy(wideTextBuffer, u__tab__005a5784);
                    textToRender.text = wideTextBuffer;
                    break;
                }
                if (leftPosition + 30 > this->lineLayoutTable[lineY].rightBorder) {
                    lineHasGlyphsUnk = FALSE;
                    if (centerCurrentLine) {
                        this->lineLayoutTable[lineY].widthForCentering
                            = this->lineLayoutTable[lineY].rightBorder - leftPosition;
                        centerCurrentLine = centreActive;
                    }
                    do {
                        lineY += currentFontLineHeight + 1;
                        do {
                            leftPosition = this->lineLayoutTable[++lineY].leftBorder;
                        } while (leftPosition == -1);
                    } while (leftPosition + 30 > this->lineLayoutTable[lineY].rightBorder);

                    if (this->useAlternateHelpTab && interactionModeUnk == 1) {
                        previousHotspotIndex = currentHotspotIndex;
                        currentHotspotIndex = tokenStartIndex;
                        ++hotspotStepCountUnk;
                        if (0 < this->cursorLineMove && 2 <= hotspotStepCountUnk) {
                            hotspotStepCountUnk = -10000;
                            this->activeHelpHotspotIndex = previousHotspotIndex + hotspotIndexOffset;
                            if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                            }
                            this->cursorLineMove = 0;
                        }
                    }
                    currentFontLineHeight = currentFontClass->lineHeight_0x14;
                }
                leftPosition += 30;
                break;
            soundDone:
                break;
            }
            case Enums::HTT_NONE: { // end of the text
                if (interactionModeUnk == 0) {
                    this->topVisibleLineIndex = lineY + currentFontLineHeight - 1;
                    do {
                        ++this->topVisibleLineIndex;
                        if (this->lineLayoutTable[this->topVisibleLineIndex].leftBorder == 25
                            && this->lineLayoutTable[this->topVisibleLineIndex].rightBorder
                                == this->dialogContentWidth - 25) {
                            break;
                        }
                    } while (this->topVisibleLineIndex < 20000);
                    this->topVisibleLineIndex += 5;
                    if (this->useAlternateHelpTab) {
                        if (lineStartY < this->helpContentScrollOffsetY) {
                            // Match-driven: two tests that fall away (three identical arms); one more stack slot
                            // reference for currentFontClass (only the first test counts), see below
                            if ((int)currentFontClass > 12345678) {
                                this->helpContentScrollOffsetY = lineStartY;
                            } else if (hotspotStepCountUnk > 87654321) {
                                this->helpContentScrollOffsetY = lineStartY;
                            } else {
                                this->helpContentScrollOffsetY = lineStartY;
                            }
                        }
                        if (lineEndY > this->helpContentScrollOffsetY + this->dialogContentHeight) {
                            this->helpContentScrollOffsetY = (lineEndY - this->dialogContentHeight) + 5;
                            DAT_TextManagerObject.helpTextLinkActive = FALSE;
                            return TRUE;
                        }
                    }
                } else if (this->useAlternateHelpTab) {
                    // Match-driven: the store is written at the head of both arms, so MSVC merges the two copies after
                    // register allocation and places them between the compare and its jump, as in the original. The
                    // barrier keeps the load from being moved in front of the compare; in the else arm the offset is a
                    // local read by two tests that fall away (three identical arms), which puts it in eax like the
                    // then arm. The second load of hotspotIndexOffset raises its stack weight by one: the tests on
                    // lineEndY, currentFontClass and tokenStartIndex (above and in the render loop) keep the slots.
                    if (0 < this->cursorLineMove) {
                        _ReadWriteBarrier();
                        int const offset = hotspotIndexOffset;
                        DAT_00df3348 = offset;
                        if (hotspotStepCountUnk == 1) {
                            this->activeHelpHotspotIndex = offset + currentHotspotIndex;
                            if (this->activeHelpHotspotIndex > this->customHelpTextLength) {
                                this->activeHelpHotspotIndex = this->customHelpTextLength;
                            }
                            this->cursorLineMove = 0;
                        }
                    } else {
                        _ReadWriteBarrier();
                        int const offset = hotspotIndexOffset;
                        if (offset > 12345678) {
                            DAT_00df3348 = offset;
                        } else if (offset > 87654321) {
                            DAT_00df3348 = offset;
                        } else {
                            DAT_00df3348 = offset;
                        }
                    }
                    if (!hotspotHandled && this->activeHelpHotspotIndex && DAT_00df334c) {
                        --this->activeHelpHotspotIndex;
                        this->tokenAtCursor = 0;
                        DAT_TextManagerObject.helpTextLinkActive = FALSE;
                        return TRUE;
                    }
                    DAT_00df334c = 0;
                }
                DAT_TextManagerObject.helpTextLinkActive = FALSE;
                return TRUE;
            }
            }
            if (textToRender.value < L' ') {
                continue;
            }

            // the language versions' text is wide: they measure and write it directly
#ifdef UNICODE
            int textWidth = currentFontClass->getWidthOfText(textToRender.text, wcslen(textToRender.text));
#else
            int textWidth = currentFontClass->getWidthOfWideText(textToRender.text, wcslen(textToRender.text));
#endif
            if (leftPosition + textWidth > this->lineLayoutTable[lineY].rightBorder) {
                lineHasGlyphsUnk = FALSE;
                if (centerCurrentLine) {
                    this->lineLayoutTable[lineY].widthForCentering
                        = this->lineLayoutTable[lineY].rightBorder - leftPosition;
                    centerCurrentLine = centreActive;
                }
                lineY += 1 + currentFontLineHeight;
                do {
                    leftPosition = this->lineLayoutTable[++lineY].leftBorder;
                } while (leftPosition == -1);
                currentFontLineHeight = currentFontClass->lineHeight_0x14;
                if (this->useAlternateHelpTab) {
                    ++hotspotStepCountUnk;
                    previousHotspotIndex = currentHotspotIndex;
                    currentHotspotIndex = tokenStartIndex;
                    if (0 < this->cursorLineMove && 2 <= hotspotStepCountUnk) {
                        hotspotStepCountUnk = -10000;
                        this->activeHelpHotspotIndex = previousHotspotIndex + hotspotIndexOffset;
                        if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                            this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                        }
                        this->cursorLineMove = 0;
                    }
                }
                if (leftPosition + textWidth > this->lineLayoutTable[lineY].rightBorder) {
                    centeringXOffset = 0;
                    if (centerCurrentLine) {
                        centeringXOffset = this->lineLayoutTable[lineY].widthForCentering / 2;
                    }
                    wordLength = wcslen(textToRender.text);
                    for (i = 0; i < wordLength; ++i) {
#ifdef UNICODE
                        int wideCharWidth = currentFontClass->getCharAdvanceWidth(textToRender.text[i]);
#else
                        int wideCharWidth = currentFontClass->getWideCharWidth(textToRender.text[i]);
#endif
                        while (leftPosition + wideCharWidth > this->lineLayoutTable[lineY].rightBorder) {

                            if (centerCurrentLine) {
                                this->lineLayoutTable[lineY].widthForCentering
                                    = this->lineLayoutTable[lineY].rightBorder - leftPosition;
                                centerCurrentLine = centreActive;
                            }
                            lineY += currentFontLineHeight + 1;
                            if (this->useAlternateHelpTab && interactionModeUnk == 1) {
                                previousHotspotIndex = currentHotspotIndex;
                                currentHotspotIndex = tokenStartIndex + i;
                                ++hotspotStepCountUnk;
                                if (0 < this->cursorLineMove && 2 <= hotspotStepCountUnk) {
                                    hotspotStepCountUnk = -10000;
                                    this->activeHelpHotspotIndex = previousHotspotIndex + hotspotIndexOffset;
                                    if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                        this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                                    }
                                    this->cursorLineMove = 0;
                                }
                            }
                            do {
                                leftPosition = this->lineLayoutTable[++lineY].leftBorder;
                            } while (leftPosition == -1);
                            if (centerCurrentLine) {
                                centeringXOffset = this->lineLayoutTable[lineY].widthForCentering / 2;
                            }
                        }
                        if (this->useAlternateHelpTab && tokenStartIndex + i == this->activeHelpHotspotIndex) {
                            lineStartY = lineY;
                            lineEndY = lineY + currentFontLineHeight;
                            if (interactionModeUnk == 1) {
                                if (isPlainTextTokenUnk) {
                                    hotspotIndexOffset = (i - currentHotspotIndex) + tokenStartIndex;
                                    if (this->cursorLineMove < 0) {
                                        this->activeHelpHotspotIndex = DAT_00df3348 + previousHotspotIndex;
                                        if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                            this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                                        }
                                        this->cursorLineMove = 0;
                                    }
                                    hotspotStepCountUnk = 0;
                                    int xPos = this->dialogContentX + centeringXOffset;
                                    int yPos = this->dialogContentY - this->helpContentScrollOffsetY;
                                    DAT_PencilRenderCore.drawLine(xPos - 1 + leftPosition, yPos - 1 + lineY,
                                        xPos - 1 + leftPosition, yPos + 1 + lineEndY, COL_DARK_LIME.shortValue);
                                    xPos = this->dialogContentX + centeringXOffset;
                                    yPos = this->dialogContentY - this->helpContentScrollOffsetY;
                                    DAT_PencilRenderCore.drawLine(xPos + leftPosition, yPos - 1 + lineY,
                                        xPos + leftPosition, yPos + 1 + lineEndY, COL_DARK_LIME.shortValue);
                                    hotspotHandled = TRUE;
                                }
                            }
                        }
                        if (interactionModeUnk == 1) {
                            int charXPos = this->dialogContentX + centeringXOffset + leftPosition;
                            int charYPos = this->dialogContentY - this->helpContentScrollOffsetY + lineY;

                            wchar_t currentChar = textToRender.text[i];
#ifdef UNICODE
                            int const newCharXPos
                                = currentFontClass->renderChar(currentChar, charXPos, charYPos, charColor, 0);
#else
                            int const newCharXPos
                                = currentFontClass->renderWideChar(currentChar, charXPos, charYPos, charColor, 0);
#endif
                            lineHasGlyphsUnk = TRUE;
                            if (DAT_MouseState.isMouseInsideBox(charXPos - this->helpContentScrollX,
                                    charYPos - this->helpContentScrollY, newCharXPos - charXPos,
                                    currentFontLineHeight + 2)) {
                                if (isPlainTextTokenUnk) {
                                    // Match-driven: two tests that fall away (three identical arms); one more
                                    // stack slot reference for tokenStartIndex, see the end case
                                    if (tokenStartIndex > 12345678) {
                                        _ReadWriteBarrier();
                                    } else if (lineY > 87654321) {
                                        _ReadWriteBarrier();
                                    } else {
                                        _ReadWriteBarrier();
                                    }
                                    this->hoveredTextIndex = tokenStartIndex + i;
                                    this->currentLinkId = currentLinkId;
                                } else {
                                    this->hoveredTextIndex = tokenStartIndex;
                                }
                            }
                        }

                        leftPosition += wideCharWidth;
                    }
                    continue;
                }
            }
            int charXPos = this->dialogContentX + leftPosition;
            int charYPos = (this->dialogContentY - this->helpContentScrollOffsetY) + lineY;
            if (centerCurrentLine) {
                charXPos += this->lineLayoutTable[lineY].widthForCentering / 2;
            }
            wordLength = wcslen(textToRender.text);
            for (i = 0; i < wordLength; ++i) {
                if (this->useAlternateHelpTab && i + tokenStartIndex == this->activeHelpHotspotIndex) {
                    if (interactionModeUnk == 1 && isPlainTextTokenUnk) {
                        DAT_PencilRenderCore.drawLine(charXPos - 1, charYPos - 1, charXPos - 1,
                            charYPos + 1 + currentFontLineHeight, COL_DARK_LIME.shortValue);
                        DAT_PencilRenderCore.drawLine(charXPos, charYPos - 1, charXPos,
                            charYPos + 1 + currentFontLineHeight, COL_DARK_LIME.shortValue);
                        hotspotHandled = TRUE;
                    }
                    lineStartY = lineY;
                    lineEndY = lineY + currentFontLineHeight;
                    if (interactionModeUnk == 1) {
                        hotspotStepCountUnk = 0;
                        hotspotIndexOffset = tokenStartIndex - currentHotspotIndex + i;
                        if (this->cursorLineMove < 0 && isPlainTextTokenUnk) {
                            this->activeHelpHotspotIndex = previousHotspotIndex + DAT_00df3348;
                            if (this->activeHelpHotspotIndex >= currentHotspotIndex) {
                                this->activeHelpHotspotIndex = currentHotspotIndex - 1;
                            }
                            this->cursorLineMove = 0;
                        }
                    }
                }

                if (interactionModeUnk == 1) {
                    int oldCharPos = charXPos;
                    wchar_t const currentChar = textToRender.text[i];
                    lineHasGlyphsUnk = TRUE;
#ifdef UNICODE
                    charXPos = currentFontClass->renderChar(currentChar, charXPos, charYPos, charColor, 0);
#else
                    charXPos = currentFontClass->renderWideChar(currentChar, charXPos, charYPos, charColor, 0);
#endif
                    if (DAT_MouseState.isMouseInsideBox(oldCharPos - this->helpContentScrollX,
                            charYPos - this->helpContentScrollY, charXPos - oldCharPos, currentFontLineHeight + 2)) {
                        if (isPlainTextTokenUnk) {
                            this->hoveredTextIndex = i + tokenStartIndex;
                            this->currentLinkId = currentLinkId;
                        } else {
                            this->hoveredTextIndex = tokenStartIndex;
                        }
                    }
                } else {
#ifdef UNICODE
                    charXPos += currentFontClass->getCharAdvanceWidth(textToRender.text[i]);
#else
                    charXPos += currentFontClass->getWideCharWidth(textToRender.text[i]);
#endif
                }
            }
            leftPosition += textWidth;
        } while (!abortProcessing);
        return FALSE;
    }

}
}
