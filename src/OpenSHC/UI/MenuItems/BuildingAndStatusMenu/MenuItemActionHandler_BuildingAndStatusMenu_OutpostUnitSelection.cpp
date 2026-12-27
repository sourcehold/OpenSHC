#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466920
            // FUNCTION: STRONGHOLDCRUSADER 0x00466710
            void MenuItemActionHandler_BuildingAndStatusMenu_OutpostUnitSelection(int bitIndex)
            {
                // Toggle the bit selected by the menu action in the currently selected
                // building's outpost unit-selection mask.
                DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].enabledUnitGroupMask
                    ^= (ushort)(1 << bitIndex);
            }

        }
    }
}
}
