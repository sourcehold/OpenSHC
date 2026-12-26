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

        // No constructor or destructor: TextManager holds an array of these, and its constructor and destructor
        // are empty in the original (folded into Constructor_Empty and DoNothing). Declaring one, even an empty
        // inline one, makes MSVC build and destroy the array with the runtime's vector iterators, which the
        // original does not link.

        void setupFontSizeClassObject(GmID fontGmID, int numberOfFontStartInGm, FontRenderType renderType,
            int baselineOffset, int lineHeight, int letterSpacing, int whiteSpaceWidth);

        int getWidthOfText(char const* text, int length);

        int getWordStartingFromPos(
            char* text, int startAndRunIndex, char* wordReceiver, int maxWordBufferSize, int* wordStartIndexOutPtr);

        void wrapTextIntoLines(char* text, int allowedWidth);

        int getCharAdvanceWidth(byte charUnk);

        int getWidthOfWideText(LPWSTR wideText, int numberOfChars);

        dword getWideCharWidth(WCHAR wChar);

        int renderText(char const* text, int textLength, int xPos, int yPos, BGR24 color, int blendStrength);

        int renderOrMeasureMultilineText(
            char* text, int xPos, int yPos, int maxWidth, BGR24 color, int blendStrength, int modeUnk);

        int renderOrMeasureMultilineWideText(
            LPWSTR _wideText, int xPos, int yPos, int maxWidth, uint color, int blendStrength, int modeUnk);

        void renderWrappedLinesUpToCharCount(int lengthUnk, int otherBlendValueUnk, int xPos, int yPos, BGR24 color);

        int renderChar(byte charId, int xPos, int yPosUnk, int bgr24, int blendStrengthUnk);

        int renderWideText(LPWSTR wideText, int textLength, int xPos, int yPos, BGR24 color, int blendStrength);

        int renderWideChar(WCHAR wideChar, int xPos, int yPos, int bgr24, int blendStrengthUnk);
    };

    static_assert_cpp98_obj(sizeof(FontSizeClass) == 36, FontSizeClass);

#pragma pack(pop)

} // namespace Text
} // namespace OpenSHC
