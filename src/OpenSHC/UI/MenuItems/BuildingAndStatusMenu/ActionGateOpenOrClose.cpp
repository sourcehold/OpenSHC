#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465700
        // FUNCTION: STRONGHOLDCRUSADER 0x004654F0
        void BuildingAndStatusMenu::ActionGateOpenOrClose(
            undefined4 playerID, int buildingID, GateCommand newGateState, int buildingUID)
        {
            if (DAT_BuildingsState.buildings[buildingID].uid == buildingUID) {
                DAT_BuildingsState.buildings[buildingID].gateCommand
                    = (OpenSHC::Map::Buildings::Enums::GateCommandByte)newGateState;
                DAT_BuildingsState.buildings[buildingID].gateKeepClosedTimer = 0;
                if (newGateState == OpenSHC::Map::Buildings::Enums::GC_CLOSE) {
                    DAT_BuildingsState.buildings[buildingID].gateCloseOpenTimer = -1;
                    DAT_BuildingsState.applyGateOrDrawbridgeOpenCloseChange(buildingID, FALSE, FALSE);
                } else if (newGateState == OpenSHC::Map::Buildings::Enums::GC_OPEN) {
                    DAT_BuildingsState.buildings[buildingID].gateCloseOpenTimer = 600;
                    DAT_BuildingsState.applyGateOrDrawbridgeOpenCloseChange(buildingID, TRUE, FALSE);
                }
            }
        }

    }
}
}
