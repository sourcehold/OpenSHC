#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0043F2B0
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_PopularityMenuSwitchButtonUnk()
        {
            DAT_GameCore::instance.popularityMessagePage ^= 1;
        }

    }
}
}
