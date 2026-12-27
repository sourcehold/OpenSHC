#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043F4F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043F2B0
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_PopularityMenuSwitchButton()
        {
            DAT_GameCore.popularityMessagePage ^= 1;
        }

    }
}
}
