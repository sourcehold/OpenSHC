#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041C580
        // FUNCTION: STRONGHOLDCRUSADER 0x0041C570
        void BuildingsState::applyGateOrDrawbridgeOpenCloseChange(int buildingID, BOOLEnum open, BOOLEnum setTimer)
        {
            if (DAT_BuildingsState.buildings[buildingID].buildingType == BT_DRAWBRIDGE) {
                int gateID = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                    DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                    DAT_BuildingsState.buildings[buildingID].widthOrHeight, BT_GATEHOUSELARGE, 0);
                if (gateID == 0) {
                    gateID = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                        DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                        DAT_BuildingsState.buildings[buildingID].widthOrHeight, BT_GATEHOUSESMALL, 0);
                    if (gateID == 0) {
                        return;
                    }
                }
                if (open) {
                    if (DAT_BuildingsState.buildings[gateID].gatePhase != OpenSHC::Map::Buildings::Enums::GP_CLOSED) {
                        return;
                    }
                    if (setTimer) {
                        DAT_BuildingsState.buildings[gateID].gateCloseOpenTimer = GAO_OPENED_BY_DRAWBRIDGE_TICKS;
                    }
                    DAT_BuildingsState.buildings[gateID].gateCommand = OpenSHC::Map::Buildings::Enums::GC_OPEN;
                } else {
                    if (DAT_BuildingsState.buildings[gateID].gatePhase != OpenSHC::Map::Buildings::Enums::GP_OPEN) {
                        return;
                    }
                    if (setTimer) {
                        DAT_BuildingsState.buildings[gateID].gateCloseOpenTimer = -1;
                    }
                    DAT_BuildingsState.buildings[gateID].gateCommand = OpenSHC::Map::Buildings::Enums::GC_CLOSE;
                }
                return;
            }
            int drawbridgeID = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                DAT_BuildingsState.buildings[buildingID].widthOrHeight, BT_DRAWBRIDGE, 0);
            int nextDrawbridgeID
                = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                    DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                    DAT_BuildingsState.buildings[buildingID].widthOrHeight, BT_DRAWBRIDGE, drawbridgeID);
            while (drawbridgeID != 0) {
                if (!open) {
                    if (DAT_BuildingsState.buildings[drawbridgeID].drawBridgeState1 == 0) {
                        DAT_BuildingsState.buildings[drawbridgeID].drawbridgeState2 = 10;
                    }
                } else if (DAT_BuildingsState.buildings[drawbridgeID].drawBridgeState1 == 2) {
                    DAT_BuildingsState.buildings[drawbridgeID].drawbridgeState2 = 11;
                }
                drawbridgeID = nextDrawbridgeID;
                nextDrawbridgeID = 0;
            }
        }

    }
}
}
