#include "../UnusedOldTitleMenu.func.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440660
        // FUNCTION: STRONGHOLDCRUSADER 0x00440420
        void UnusedOldTitleMenu::MenuItemActionHandler_UnusedOldTitleMenu_General(int param_1)
        {
            DAT_WindowAndDirectDraw.postWindowCloseMessage = 1;
        }

    }
}
}
