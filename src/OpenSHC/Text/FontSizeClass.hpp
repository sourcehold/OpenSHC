/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Text/FontSizeClass.hpp'
*/

#pragma once

#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/IO/Graphics/GmIDInt.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Text/FontRenderType.hpp"
#include "OpenSHC/Text/FontRenderTypeInt.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Text {

    using OpenSHC::IO::Graphics::GmID;
    using OpenSHC::IO::Graphics::GmIDInt;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Text::FontRenderType;
    using OpenSHC::Text::FontRenderTypeInt;

#pragma pack(push, 1)

    // SIZE: 0x00000024
    class FontSizeClass {
    public:
        GmIDInt fontGmID_0x0; // 0x00000000 length: 4
        dword numberOfFontStartInGm_0x4; // 0x00000004 length: 4
        int fontStartImageId_0x8; // 0x00000008 length: 4
        FontRenderTypeInt renderType_0xc; // 0x0000000C length: 4
        int baselineOffset_0x10; // 0x00000010 length: 4
        int lineHeight_0x14; // 0x00000014 length: 4
        int letterSpacing_0x18; // 0x00000018 length: 4
        int whiteSpaceWidth_0x1c; // 0x0000001C length: 4
        HGDIOBJ hgdiobj; // 0x00000020 length: 4
#ifdef OPENSHC_LOCALIZED
        // The language versions write text with Windows fonts: hgdiobj is the font, which yOffset moves down, and dc
        // the device context of the surface while a text is measured
        int yOffset; // 0x00000024 length: 4
        HDC dc; // 0x00000028 length: 4
#endif

        // No constructor, and a destructor only in the language versions, which delete the font: TextManager holds
        // an array of these, and its constructor and destructor are empty in the English original (folded into
        // Constructor_Empty and DoNothing). Declaring one, even an empty inline one, makes MSVC build and destroy the
        // array with the runtime's vector iterators, which the English original does not link.

        void setupFontSizeClassObject(GmID fontGmID, int numberOfFontStartInGm, FontRenderType renderType,
            int baselineOffset, int lineHeight, int letterSpacing, int whiteSpaceWidth);

        // The text functions take the text of the build: the language versions (UNICODE) have wide text, which they
        // write with Windows fonts, and overloads for multibyte text that convert it; the English ones have functions
        // for wide text that convert it to theirs. The English declarations keep their order: it numbers the symbols.
        int getWidthOfText(TCHAR const* text, int length);

#ifndef OPENSHC_CJK
        int getWordStartingFromPos(
            TCHAR* text, int startAndRunIndex, TCHAR* wordReceiver, int maxWordBufferSize, int* wordStartIndexOutPtr);
#endif

        void wrapTextIntoLines(TCHAR* text, int allowedWidth);

        int getCharAdvanceWidth(TBYTE charUnk);

#ifndef UNICODE
        int getWidthOfWideText(LPWSTR wideText, int numberOfChars);

        dword getWideCharWidth(WCHAR wChar);
#endif

        int renderText(TCHAR const* text, int textLength, int xPos, int yPos, BGR24 color, int blendStrength);

        int renderOrMeasureMultilineText(
            TCHAR* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk);

#ifndef UNICODE
        int renderOrMeasureMultilineWideText(
            LPWSTR _wideText, int xPos, int yPos, int maxWidth, uint color, int blendStrength, int modeUnk);
#endif

        void renderWrappedLinesUpToCharCount(int lengthUnk, int otherBlendValueUnk, int xPos, int yPos, BGR24 color);

        int renderChar(TBYTE charId, int xPos, int yPosUnk, int bgr24, int blendStrengthUnk);

#ifdef UNICODE
        ~FontSizeClass();

        void createFont(LPCSTR faceName, int height, int weight, int yOffset);

        void selectSurfaceDC();

        void releaseSurfaceDC();

        int getCharWidthInSurfaceDC(WCHAR wideChar);

        int getWidthOfText(char const* text, int length);

        int getMultiByteCharWidth(char character);

        int renderText(char const* text, int textLength, int xPos, int yPos, BGR24 color, int blendStrength);

        int renderOrMeasureMultilineText(
            char* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk);
#else
        int renderWideText(LPWSTR wideText, int textLength, int xPos, int yPos, BGR24 color, int blendStrength);

        int renderWideChar(WCHAR wideChar, int xPos, int yPos, int bgr24, int blendStrengthUnk);
#endif
    };

#ifdef OPENSHC_LOCALIZED
    static_assert_cpp98_obj(sizeof(FontSizeClass) == 44, FontSizeClass);
#else
    static_assert_cpp98_obj(sizeof(FontSizeClass) == 36, FontSizeClass);
#endif

#pragma pack(pop)

} // namespace Text
} // namespace OpenSHC
