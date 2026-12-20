#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A660
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A650
    void Buildings::VersionUpgradeKnightsAndStables()
    {
        for (int buildingID = 0; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_STABLES) {
                DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount = 0;
                for (int unitID = 0; unitID < OPENSHC_MAX_UNITS; ++unitID) {
                    if (DAT_UnitsState.units[unitID].unitType == Units::UT_E_KNIGHT
                        && DAT_UnitsState.units[unitID].supplyBuildingID == buildingID
                        && DAT_UnitsState.units[unitID].supplyBuildingUID
                            == DAT_BuildingsState.buildings[buildingID].uid) {
                        DAT_BuildingsState.buildings[buildingID]
                            .insideUnitID[DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount]
                            = unitID;
                        DAT_BuildingsState.buildings[buildingID]
                            .insideUnitUID[DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount]
                            = DAT_UnitsState.units[unitID].uid;
                        DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount += 1;
                        if (DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount >= 4) {
                            break;
                        }
                    }
                }
            }
        }
    }

}
}
