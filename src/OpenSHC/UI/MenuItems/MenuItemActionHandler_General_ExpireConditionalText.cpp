#include "../MenuItems.func.hpp"

#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F6A70
    void MenuItems::MenuItemActionHandler_General_ExpireConditionalText(int param_1, ...)
    {
        DAT_BottomLeftTextDisplayState.hasPassedCountdownOrDuration();
    }

}
}
