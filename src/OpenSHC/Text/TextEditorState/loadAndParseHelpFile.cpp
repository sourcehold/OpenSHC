#include "../TextEditorState.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x0045F580
    BOOLEnum TextEditorState::loadAndParseHelpFile(char const* searchedPart)
    {
        FILE* _File = this->readCrusaderHelpHlp(searchedPart);
        if (_File) {
            OS::_fclose(_File);
            if (this->helpSectionParseSucceeded) {
                return TRUE;
            }
        }
        return FALSE;
    }

}
}
