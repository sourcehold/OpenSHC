#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0041A650
    void Buildings::VersionUpgradeKnightsAndStables()
    {
        for (int buildingID = 0; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_STABLES) {
                DAT_BuildingsState.buildings[buildingID].randomOutpostField = 0;
                for (int unitID = 0; unitID < 2500; ++unitID) {
                    if (DAT_UnitsState.units[unitID].unitType == Units::UT_E_KNIGHT
                        && DAT_UnitsState.units[unitID].horseOriginStablesBuildingIndexUnk == buildingID
                        && DAT_UnitsState.units[unitID].horseOriginStableIDUnk
                            == DAT_BuildingsState.buildings[buildingID].uid) {
                        DAT_BuildingsState.buildings[buildingID]
                            .insideUnitID[DAT_BuildingsState.buildings[buildingID].randomOutpostField] = unitID;
                        DAT_BuildingsState.buildings[buildingID]
                            .insideUnitUID[DAT_BuildingsState.buildings[buildingID].randomOutpostField]
                            = DAT_UnitsState.units[unitID].uid;
                        DAT_BuildingsState.buildings[buildingID].randomOutpostField += 1;
                        if (DAT_BuildingsState.buildings[buildingID].randomOutpostField >= 4) {
                            break;
                        }
                    }
                }
            }
        }
    }

}
}
