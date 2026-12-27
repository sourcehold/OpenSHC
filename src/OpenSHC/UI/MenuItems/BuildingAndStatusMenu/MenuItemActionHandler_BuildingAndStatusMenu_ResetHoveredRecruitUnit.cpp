#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/INT_00df3350.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00464BD0
            // FUNCTION: STRONGHOLDCRUSADER 0x004649C0
            void MenuItemActionHandler_BuildingAndStatusMenu_ResetHoveredRecruitUnit() { INT_00df3350 = -1; }

        }
    }
}
}
