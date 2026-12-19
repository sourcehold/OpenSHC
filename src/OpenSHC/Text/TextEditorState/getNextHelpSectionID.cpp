#include "../TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x0045D950
    int TextEditorState::getNextHelpSectionID(int param_1)
    {
        for (int index = 0; DAT_UserHelpDefinedData.helpFonts[index].fontSize != -1; ++index) {
            if (DAT_UserHelpDefinedData.helpFonts[index].fontSize != param_1) {
                continue;
            }

            ++index;
            if (DAT_UserHelpDefinedData.helpFonts[index].fontSize == -1) {
                index = 0;
            }
            return DAT_UserHelpDefinedData.helpFonts[index].fontSize;
        }
        return -1;
    }

}
}
