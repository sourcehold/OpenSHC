#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004655C0
        // FUNCTION: STRONGHOLDCRUSADER 0x004653B0
        void BuildingAndStatusMenu::ActionOpenOrCloseDrawbridge(
            undefined4 param_1, int buildingID, int value, int buildingUID)
        {
            if (DAT_BuildingsState.buildings[buildingID].uid == buildingUID) {
                DAT_BuildingsState.buildings[buildingID].drawbridgeState2 = (byte)value;
                if (value == 10) {
                    DAT_BuildingsState.applyGateOrDrawbridgeOpenCloseChange(buildingID, FALSE, TRUE);
                } else {
                    DAT_BuildingsState.applyGateOrDrawbridgeOpenCloseChange(buildingID, TRUE, TRUE);
                }
            }
        }

    }
}
}
