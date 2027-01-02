#include "../TextEditorState.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/string-macros.hpp"
#include "OpenSHC/wstring-macros.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x0045F470
    FILE* TextEditorState::readCrusaderHelpHlp(LPCSTR searchedPart)
    {
        this->helpSectionParseSucceeded = FALSE;

        WCHAR searchedPartWide[200];
        DAT_WideCharMultiByteState.multiByteToWideCharacter(searchedPartWide, searchedPart);
#ifdef OPENSHC_EXTREME
        DAT_ResourceManager.resolveResourceFileName(IO::FRT_HELP, S_CRUSADER_EXTREME_HELP_HLP_005A5630);
#else
        DAT_ResourceManager.resolveResourceFileName(IO::FRT_HELP, S_CRUSADER_HELP_HLP_005A5620);
#endif

#ifdef UNICODE
        FILE* _File = OS::_fopen(DAT_ResourceManager.getFileNameOfCurrentActiveResource(), S_RB_005A4E18);
#else
        char const* const _Filename = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
        FILE* _File = OS::_fopen(_Filename, S_RB_005A4E18);
#endif
        if (_File) {
            OS::_fseek(_File, 2, FILE_BEGIN); // Skip BOM?

            int wideChar;
            for (;;) {
                wideChar = OS::_fgetwc(_File);
                if (wideChar != L'<') {
                    if (wideChar == WEOF) {
                        return _File;
                    }
                    continue;
                }
                wchar_t* hlpPart = this->parseHLPPart(_File);
                if (!hlpPart || OS::__wcsicmp(U_SECTION_005A5610, hlpPart)) {
                    continue;
                }
                wchar_t* sectionHlpPart = this->parseHLPPart(_File);
                if (!sectionHlpPart || OS::__wcsicmp(searchedPartWide, sectionHlpPart)) {
                    continue;
                }
                break;
            };

            do {
                wideChar = OS::_fgetwc(_File);
                if (wideChar == L'>') {
                    this->helpSectionParseSucceeded = TRUE;
                    break;
                }
            } while (wideChar != WEOF);
        }

        return _File;
    }

}
}
