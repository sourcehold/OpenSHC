#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004652A0
        void BuildingAndStatusMenu::ActionSetBuildingProductionType(
            undefined4 playerID, int buildingID, int producedItemType, int buildingUID)
        {
            if (DAT_BuildingsState::instance.buildings[buildingID].uid == buildingUID) {
                DAT_BuildingsState::instance.buildings[buildingID].producedItemType = producedItemType;
            }
        }

    }
}
}
