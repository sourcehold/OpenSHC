#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004654B0
        // FUNCTION: STRONGHOLDCRUSADER 0x004652A0
        void BuildingAndStatusMenu::ActionSetBuildingProductionType(
            undefined4 playerID, int buildingID, int producedItemType, int buildingUID)
        {
            if (DAT_BuildingsState.buildings[buildingID].uid == buildingUID) {
                DAT_BuildingsState.buildings[buildingID].producedItemType = producedItemType;
            }
        }

    }
}
}
