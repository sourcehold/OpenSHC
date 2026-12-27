#include "../General.func.hpp"

#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace General {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440650
            // FUNCTION: STRONGHOLDCRUSADER 0x00440410
            void MenuItemActionHandler_General_PassClickThrough(int param_1) { DAT_StopHandlingMenuItems = 0; }

        }
    }
}
}
