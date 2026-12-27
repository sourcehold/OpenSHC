#include "../MenuItems.func.hpp"

#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F6E00
    // FUNCTION: STRONGHOLDCRUSADER 0x004F6A70
    void MenuItems::MenuItemActionHandler_General_ExpireConditionalText(int param_1)
    {
        DAT_BottomLeftTextDisplayState.updateDisplayedTextTimers();
    }

}
}
