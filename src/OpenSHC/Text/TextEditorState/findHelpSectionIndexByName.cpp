#include "../TextEditorState.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045D340
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D140
    int TextEditorState::findHelpSectionIndexByName(char* param_1)
    {
        for (int counter = 0; counter < this->helpSectionCount; ++counter) {
            if (!OS::__stricmp(DAT_UserHelpDefinedData.HelpSections[counter], param_1)) {
                return counter;
            }
        }
        return -1;
    }

}
}
