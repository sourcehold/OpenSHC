#include "../TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045DC20
    // FUNCTION: STRONGHOLDCRUSADER 0x0045DA20
    int TextEditorState::getNextHelpColorEntryIndex(int param_1)
    {
        int newIndex = param_1 + 1;
        if (DAT_UserHelpDefinedData.helpColors[newIndex].name_0x0 == NULL) {
            newIndex = 0;
        }
        return newIndex;
    }

}
}
