#include "../TextEditorState.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/Enums/HelpTextPicturePositionToken.hpp"
#include "OpenSHC/string-macros.hpp"
#include "OpenSHC/wstring-macros.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x0045DB40
    void TextEditorState::saveHelpFileToResource()
    {
        DAT_ResourceManager.resolveResourceFileName(
            IO::FRT_HELP, DAT_UserHelpDefinedData.HelpSections[this->currentHelpSectionID]);
#ifdef UNICODE
        FILE* _File = OS::_fopen(DAT_ResourceManager.getFileNameOfCurrentActiveResource(), S_WB_005A5510);
#else
        char const* const _Filename = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
        FILE* _File = OS::_fopen(_Filename, S_WB_005A5510);
#endif
        if (!_File) {
            return;
        }
        wchar_t const utf16bom = L'\uFEFF';
        OS::_fwrite((void*)&utf16bom, sizeof(wchar_t), 1, _File);

        OS::_fwprintf(_File, U__HEADER__005A54FC);
        for (int i = 0; i < this->graphicFileCount; ++i) {
            OS::_fwprintf(_File, U__LOADPIC_S__005A54DC, this->graphicFileNames[i]);
        }
        OS::_fwprintf(_File, U__HEADER__005A54C4);
        OS::_fwprintf(_File, U__BODY__005A54B4);

        for (int i = 0; this->helpTextBuffer[i];) {
            HelpTextToken const switchValue = (HelpTextToken)this->helpTextBuffer[i];
            i += 1;
            switch (switchValue) {
            case Enums::HTT_PIC:
                OS::_fwprintf(_File, U__PIC__D__005A54A0, this->helpTextBuffer[i]);
                i += 1;
                switch ((Enums::HelpTextPicturePositionToken)this->helpTextBuffer[i]) {
                case Enums::HTPPT_LEFT:
                    OS::_fwprintf(_File, U_LEFT__005A5494);
                    i += 2;
                    break;
                case Enums::HTPPT_RIGHT:
                    OS::_fwprintf(_File, U_RIGHT__005A5484);
                    i += 2;
                    break;
                case Enums::HTPPT_CENTRE:
                    OS::_fwprintf(_File, U_CENTRE__005A5474);
                    i += 2;
                    break;
                case Enums::HTPPT_HERE:
                    OS::_fwprintf(_File, U_HERE__005A5468);
                default:
                    i += 2;
                    break;
                }
                break;
            case Enums::HTT_FONT:
                OS::_fwprintf(_File, U__FONT__D__005A5454, this->helpTextBuffer[i]);
                i += 2;
                break;
            case Enums::HTT_COLOUR:
                OS::_fwprintf(_File, U__COLOUR_D__005A543C, this->helpTextBuffer[i]);
                i += 2;
                break;
            case Enums::HTT_LINKCOLOUR:
                OS::_fwprintf(_File, U__LINKCOLOUR_D__005A541C, this->helpTextBuffer[i]);
                i += 2;
                break;
            case Enums::HTT_LINK:
                OS::_fwprintf(
                    _File, U__LINK__S__005A5404, DAT_UserHelpDefinedData.HelpSections[this->helpTextBuffer[i]]);
                i += 2;
                break;
            case Enums::HTT_INCLUDE:
                OS::_fwprintf(
                    _File, U__INCLUDE__S__005A53E4, DAT_UserHelpDefinedData.HelpSections[this->helpTextBuffer[i]]);
                i += 2;
                break;
            case Enums::HTT_ENDLINK:
                OS::_fwprintf(_File, U__LINK__005A53D4);
                break;
            case Enums::HTT_NEWPARAGRAPH:
                OS::_fwprintf(_File, U__NEWPARAGRAPH__005A53B0);
                break;
            case Enums::HTT_CENTRE:
                OS::_fwprintf(_File, U__CENTRE__005A539C);
                break;
            case Enums::HTT_ENDCENTRE:
                OS::_fwprintf(_File, U__CENTRE__005A5388);
                break;
            case Enums::HTT_SOUND:
                OS::_fwprintf(_File, U__SOUND__D__005A5370, this->helpTextBuffer[i]);
                i += 2;
                break;
            case Enums::HTT_STRING:
                OS::_fwprintf(_File, U__STRING__D__005A5358, this->helpTextBuffer[i]);
                i += 2;
                break;
            default:
                OS::_fwprintf(_File, U__C_005A5350, (wchar_t)switchValue);
                break;
            }
        }

        OS::_fwprintf(_File, U__BODY__005A533C);
        OS::_fclose(_File);
    }

#undef MACRO_TEXT_ACCESS

}
}
