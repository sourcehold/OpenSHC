#include "../TextManager.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/WindowsHelper/Enums/CodePage.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

#ifdef UNICODE
#include <locale.h>
#endif

// the name of the text's language, which is compared as multibyte text
#ifdef UNICODE
#define LANGUAGE_NAME this->getMultiByteTextStringInGroupAtOffset(DE::SHCDE::TEXT_LANGUAGE, 0)
#else
#define LANGUAGE_NAME this->getTextStringInGroupAtOffset(DE::SHCDE::TEXT_LANGUAGE, 0)
#endif

namespace OpenSHC {
namespace Text {

    // The language versions keep the text of cr.tex wide, as the file has it, and compare the name of its language
    // converted to multibyte. The Chinese and Japanese ones write it with code page 932, the others with 1252.
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00473C60
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00473C60
    // FUNCTION: STRONGHOLDCRUSADER 0x00473870
    void TextManager::loadCRTex()
    {
#ifdef OPENSHC_CJK
        this->codePage = (WindowsHelper::Enums::CodePage)932;
        setlocale(LC_ALL, S__932_005A79B0);
#else
        this->codePage = WindowsHelper::Enums::CP_WINDOWS_1252;
#endif
        this->isGlyphBoxHidden = 1;
        this->helpTextLinkActive = FALSE;
        this->textSurfaceTarget = Rendering::Enums::RT_SCREEN_MENU;
        this->field_0x1348 = 0;
        int file = OS::_ucrt_open(S_CR_TEX_005A6334, _O_BINARY, 0);
        if (file == -1) {
            return;
        }
        OS::_ucrt_read(file, this->textOffsets, sizeof(this->textOffsets));
#ifdef UNICODE
        OS::_ucrt_read(file, this->textStart, sizeof(this->textStart));
#else
        LPWSTR wideText = (LPWSTR)OS::_malloc(702000);
        OS::_ucrt_read(file, wideText, 702000);
        DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(this->textStart, wideText, 351000);
#endif
        this->isAlternativeCodePage = FALSE;
        this->gameLanguage = GL_ENGLISH;
        if (OS::__stricmp(S_POLISH_005A632C, LANGUAGE_NAME) == 0) {
            this->codePage = WindowsHelper::Enums::CP_WINDOWS_1250;
            this->isAlternativeCodePage = TRUE;
#ifndef UNICODE
            DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(this->textStart, wideText, 351000);
#endif
            this->gameLanguage = GL_POLISH;
        } else if (OS::__stricmp(S_ENGLISH_005A6324, LANGUAGE_NAME) == 0) {
            this->gameLanguage = GL_ENGLISH;
        } else if (OS::__stricmp(S_AMERICAN_005A6318, LANGUAGE_NAME) == 0) {
            this->gameLanguage = GL_AMERICAN;
        } else if (OS::__stricmp(S_GERMAN_005A6310, LANGUAGE_NAME) == 0) {
            this->gameLanguage = GL_GERMAN;
        } else if (OS::__stricmp(S_FRENCH_005A6308, LANGUAGE_NAME) == 0) {
            this->gameLanguage = GL_FRENCH;
        } else if (OS::__stricmp(S_ITALIAN_005A6300, LANGUAGE_NAME) == 0) {
            this->gameLanguage = GL_ITALIAN;
        } else if (OS::__stricmp(S_SPANISH_005A62F8, LANGUAGE_NAME) == 0) {
            this->gameLanguage = GL_SPANISH;
        }
        OS::_ucrt_close(file);
        this->field_0x1348 = 1;
        this->firstCharIconEnabled = 0;
        this->firstCharIconSpacingEnabled = 0;
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->field_0x1334), 0, this->field_0x1334);
        this->resetTextClipRange();
        this->lineHeightOverride = 0;
    }

}
}
