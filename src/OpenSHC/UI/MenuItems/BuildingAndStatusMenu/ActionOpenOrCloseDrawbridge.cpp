#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004653B0
        void BuildingAndStatusMenu::ActionOpenOrCloseDrawbridge(
            undefined4 param_1, int buildingID, int value, int buildingUID)
        {
            if (DAT_BuildingsState::instance.buildings[buildingID].uid == buildingUID) {
                DAT_BuildingsState::instance.buildings[buildingID].drawbridgeState2 = (byte)value;
                if (value == 10) {
                    MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::applyGateOrDrawbridgeOpenCloseChange,
                        DAT_BuildingsState::ptr)(buildingID, FALSE, TRUE);
                } else {
                    MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::applyGateOrDrawbridgeOpenCloseChange,
                        DAT_BuildingsState::ptr)(buildingID, TRUE, TRUE);
                }
            }
        }

    }
}
}
