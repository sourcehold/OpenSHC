#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043AA90
        // FUNCTION: STRONGHOLDCRUSADER 0x0043A850
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_ForceMenuRedraw()
        {
            DAT_GameCore.countdown = 1;
        }

    }
}
}
