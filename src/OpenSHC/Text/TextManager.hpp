/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Text/TextManager.hpp'
*/

#pragma once

#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTargetInt.hpp"
#include "OpenSHC/Text/Enums/SlantedFontSetInt.hpp"
#include "OpenSHC/Text/FontSizeClass.hpp"
#include "OpenSHC/Text/GameLanguageInt.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/CodePageInt.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Text {

    using OpenSHC::DE::SHCDE::eTextSections;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Rendering::Enums::RenderTargetInt;
    using OpenSHC::Text::FontSizeClass;
    using OpenSHC::Text::GameLanguageInt;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::Text::Enums::SlantedFontSetInt;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;
    using OpenSHC::WindowsHelper::Enums::CodePageInt;

#pragma pack(push, 1)

    // SIZE: 0x00057274
    class TextManager {
    public:
        int currentXOffset; // 0x00000000 length: 4
        dword lastMultilineTextHeight; // 0x00000004 length: 4
        int textClipMin; // 0x00000008 length: 4
        int textClipMax; // 0x0000000C length: 4
        CodePageInt codePage; // 0x00000010 length: 4
        dword isGlyphBoxHidden; // 0x00000014 length: 4
        BOOLEnum helpTextLinkActive; // 0x00000018 length: 4
        RenderTargetInt textSurfaceTarget; // 0x0000001C length: 4
        BOOLEnum renderPlusSignForNumbers; // 0x00000020 length: 4
        int firstCharIconEnabled; // 0x00000024 length: 4
        int firstCharIconSpacingEnabled; // 0x00000028 length: 4
        BOOLEnum drawingTextShadow; // 0x0000002C length: 4
        BOOLEnum isSingleLineMode; // 0x00000030 length: 4
        dword lineHeightOverride; // 0x00000034 length: 4
        dword textColor; // 0x00000038 length: 4
        int imagesPerFontSet; // 0x0000003C length: 4
        BOOLEnum isAlternativeCodePage; // 0x00000040 length: 4
        GameLanguageInt gameLanguage; // 0x00000044 length: 4
        FontSizeClass fontSizeClassArray[20]; // 0x00000048 length: 720
        // the language versions (UNICODE) keep their text wide, which moves everything behind it
        TCHAR wrappedLines[32][128]; // 0x00000318 length: 4096
        int wrappedLineCount; // 0x00001318 length: 4
        undefined1 padding_0x131c[4]; // 0x0000131C length: 4
        char integerTextBuffer[20]; // 0x00001320 length: 20
        char field_0x1334[20]; // 0x00001334 length: 20
        dword field_0x1348; // 0x00001348 length: 4
        int textOffsets[260]; // 0x0000134C length: 1040
        TCHAR textStart[351000]; // 0x0000175C length: 351000

    private:
        TextManager(TextManager const&);
        void operator=(TextManager const&);

    public:
        TextManager();
        ~TextManager();

        void renderInGameText(TCHAR const* textAddress, int xParam, int yParam, TextAlignment alignment, uint color1,
            uint color2, int fontSize, BOOLEnum keepOffsetX);

        void renderTextToScreenNoBlend(char const* textAddress, int xParam, int yParam, TextAlignment alignment,
            BGR24 color, int fontSize, BOOLEnum keepOffsetX);

        void renderTextFromTextGroupWithShadowNoBlend(eTextSections textGroupIndex, int textNumInGroup, int xPosition,
            int yPosition, TextAlignment textShift, uint color, uint param_7, int fontSize, BOOLEnum param_9);

        void renderTextFromTextGroupNoBlend(eTextSections textOffsetIndex, int textNumInGroup, int xParam, int yParam,
            TextAlignment alignment, uint color, int fontSize, BOOLEnum keepOffsetX);

        void renderTextFromTextGroupWithShadow(eTextSections textOffsetIndex, int textNumInGroup, int xParam,
            int yParam, TextAlignment alignment, uint color1, uint color2, int fontSize, BOOLEnum keepOffsetX,
            int blendStrength);

        void renderTextFromTextGroup(eTextSections offsetIndex, int numInGroup, int xParam, int yParam,
            TextAlignment alignment, uint color, int fontSize, BOOLEnum keepOffsetX, int blendStrength);

        int computeMultilineTextHeightFromTextGroup(
            eTextSections textOffsetIndex, int textNumInGroup, int maxWidth, int fontSize);

        void renderMultilineTextFromTextGroup(eTextSections textOffsetIndex, int textNumInGroup, int xPos, int yPos,
            int maxWidth, uint color, int fontSize, int blendStrength);

        void renderMultilineTextFromTextGroupNoBlend(eTextSections textOffsetIndex, int textNumInGroup, int xPos,
            int yPos, int maxWidth, uint color, int fontSize);

        void renderMultilineTextFromTextGroupWithShadow(eTextSections textOffsetIndex, int textNumInGroup, int xPos,
            int yPos, int maxWidth, uint color1, uint color2, int fontSize, int blendStrength);

        void renderSingleLineTextFromTextGroup(eTextSections textOffsetIndex, int textNumInGroup, int xPos, int yPos,
            int maxWidth, uint color, int fontSize, int blendStrength);

        void renderNumber(
            int number, int xPosition, int yPosition, uint color1, uint color2, int fontSize, BOOLEnum keepOffsetX);

        void renderLeftAlignedNumberToScreen(
            int number, int xParam, int yParam, uint color, int fontSize, BOOL keepOffsetX);

        void renderNumberToScreen(int number, int xParam, int yParam, TextAlignment alignment, uint color, int fontSize,
            BOOLEnum keepOffsetX);

        int computeTextWidthForTextGroup(eTextSections textOffsetIndex, int textNumInGroup, int fontSize);

        void setupFontSizeClassObjects();

        void setTextClipRange(dword param_1, dword param_2);

        void resetTextClipRange();

        void trimText(TCHAR* text, int allowedWidth, int fontSize);

        int getTextPrefixWidth(TCHAR const* text, int cursorIndex, int fontSize);

        void fillIntegerTextBuffer(int numberInt);

        TCHAR* getTextStringInGroupAtOffset(eTextSections offsetIndex, int numInGroup);
#ifdef UNICODE
        // The text converted to multibyte, in a buffer the next call overwrites
        char* getMultiByteTextStringInGroupAtOffset(eTextSections offsetIndex, int numInGroup);
#endif

        void renderSlantedNumberDigit(int numberToRenderUnk, int xPosUnk, int yPosUnk, int integerPartToRenderUnk,
            int bgr24, SlantedFontSetInt digitSet, BOOL useCurrentXOffsetUnk);

        int calcRenderedNumberWidth(int number, SlantedFontSetInt fontSet);

        int getCharWidth(TCHAR character, int fontSize);

        int computeTextWidth(TCHAR const* text, int fontSize);
#ifdef UNICODE
        int computeTextWidth(char const* text, int fontSize);
#endif

        int computeNumberTextWidth(int param_1, int param_2);

        void loadCRTex();

        void renderMultilineText(
            TCHAR* text, int xPos, int yPos, int maxWidth, uint color, int fontSize, int blendStrength);

        void renderMultilineTextWithShadow(
            TCHAR* text, int xPos, int yPos, int maxWidth, uint color1, uint color2, int fontSize, int blendStrength);
#ifdef UNICODE
        void renderMultilineTextWithShadow(
            char* text, int xPos, int yPos, int maxWidth, uint color1, uint color2, int fontSize, int blendStrength);
#endif

        void renderMultilineWideTextWithShadow(LPWSTR _wideText, int xPos, int yPos, int maxWidth, uint color1,
            uint color2, int fontSize, int blendStrength);

        void renderTypewriterText(int lengthUnk, int otherBlendValueUnk, int xPos, int yPos, uint color, int fontSize);

        void renderTextToScreen(TCHAR const* textAddress, int xParam, int yParam, int alignmentOrCenterWidth,
            BGR24 color, int fontSize, BOOLEnum keepOffsetX, int blendStrength);
#ifdef UNICODE
        void renderTextToScreen(char const* textAddress, int xParam, int yParam, int alignmentOrCenterWidth,
            BGR24 color, int fontSize, BOOLEnum keepOffsetX, int blendStrength);
#endif

        void renderWideText(LPWSTR wideText, int xPos, int yPos, TextAlignment alignment, uint color, int fontSize,
            BOOL keepXOffset, int blendStrength);

        void renderNumberWithShadow(int integer, int xPosition, int yPosition, TextAlignment textShift, uint color,
            uint param_6, int fontSize, BOOLEnum param_8, int param_9);

        void renderNumberToScreenWithBlend(int number, int xParam, int yParam, TextAlignment alignment, uint color,
            int fontSize, BOOLEnum keepOffsetX, int blendStrength);

        void renderInGameTextWithShadow(TCHAR const* textAddress, int xParam, int yParam, TextAlignment alignment,
            uint foregroundColor, uint backgroundColor, int fontSize, BOOLEnum keepOffsetX, int blendStrength);
#ifdef UNICODE
        void renderInGameTextWithShadow(char const* textAddress, int xParam, int yParam, TextAlignment alignment,
            uint foregroundColor, uint backgroundColor, int fontSize, BOOLEnum keepOffsetX, int blendStrength);
#endif
    };

#ifdef OPENSHC_LOCALIZED
    static_assert_cpp98_obj(sizeof(TextManager) == 712236, TextManager);
#else
    static_assert_cpp98_obj(sizeof(TextManager) == 356980, TextManager);
#endif

#pragma pack(pop)

} // namespace Text
} // namespace OpenSHC
