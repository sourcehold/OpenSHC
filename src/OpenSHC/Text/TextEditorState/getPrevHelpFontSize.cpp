#include "../TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045DB90
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D990
    int TextEditorState::getPrevHelpFontSize(int param_1)
    {
        for (int index = 0; DAT_UserHelpDefinedData.helpFonts[index].fontSize != -1; ++index) {
            if (DAT_UserHelpDefinedData.helpFonts[index].fontSize == param_1) {
                --index;
                if (index < 0) {
                    for (index = 0; DAT_UserHelpDefinedData.helpFonts[index].fontSize != -1; ++index) {}
                    --index;
                }
                return DAT_UserHelpDefinedData.helpFonts[index].fontSize;
            }
        }
        return -1;
    }

}
}
