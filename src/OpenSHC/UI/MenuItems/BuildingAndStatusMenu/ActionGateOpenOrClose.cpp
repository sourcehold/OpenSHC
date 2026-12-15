#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004654F0
        void BuildingAndStatusMenu::ActionGateOpenOrClose(
            undefined4 playerID, int buildingID, GateCommand newGateState, int buildingUID)
        {
            if (DAT_BuildingsState::instance.buildings[buildingID].uid == buildingUID) {
                DAT_BuildingsState::instance.buildings[buildingID].gateCommand
                    = (OpenSHC::Map::Buildings::Enums::GateCommandByte)newGateState;
                DAT_BuildingsState::instance.buildings[buildingID].gateKeepClosedTimer = 0;
                if (newGateState == OpenSHC::Map::Buildings::Enums::GC_CLOSE) {
                    DAT_BuildingsState::instance.buildings[buildingID].gateCloseOpenTimer = -1;
                    MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::applyGateOrDrawbridgeOpenCloseChange,
                        DAT_BuildingsState::ptr)(buildingID, FALSE, FALSE);
                } else if (newGateState == OpenSHC::Map::Buildings::Enums::GC_OPEN) {
                    DAT_BuildingsState::instance.buildings[buildingID].gateCloseOpenTimer = 600;
                    MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::applyGateOrDrawbridgeOpenCloseChange,
                        DAT_BuildingsState::ptr)(buildingID, TRUE, FALSE);
                }
            }
        }

    }
}
}
