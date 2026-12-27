#include "../MenuItems.func.hpp"

#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F6DF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F6A60
    void MenuItems::MenuItemRenderFunction_General_DisplayConditionalText(int textID)
    {
        DAT_BottomLeftTextDisplayState.renderDisplayedText(textID);
    }

}
}
