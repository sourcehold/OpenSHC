#include "../Tutorial.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_FileDoesntExist.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BC720
    // FUNCTION: STRONGHOLDCRUSADER 0x004BC5B0
    BOOLEnum Tutorial::FileExists(char* param_1)
    {
        FILE* _File = OpenSHC::OS::_fopen(param_1, S_RB_005A4E18);
        if (!_File) {
            DAT_FileDoesntExist = TRUE;
            return FALSE;
        }
        OpenSHC::OS::_fclose(_File);
        DAT_FileDoesntExist = FALSE;
        return TRUE;
    }

}
}
