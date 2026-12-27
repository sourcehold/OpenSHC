#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Globals/DAT_00b95b68.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043FEC0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043FC80
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_ArmySwitchButton()
        {
            DAT_00b95b68 += 1;
            if ((int)DAT_00b95b68 > 2) {
                DAT_00b95b68 = 0;
            }
        }

    }
}
}
