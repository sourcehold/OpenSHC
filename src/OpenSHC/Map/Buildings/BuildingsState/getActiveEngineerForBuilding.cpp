#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040E9A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040E990
        uint BuildingsState::getActiveEngineerForBuilding(int buildingID)
        {
            int const unitID = DAT_BuildingsState.buildings[buildingID].workerID[0];
            if (DAT_BuildingsState.buildings[buildingID].workerUID[0] != DAT_UnitsState.units[unitID].uid) {
                return 0;
            }
            if (DAT_UnitsState.units[unitID].logicalState != Units::ULS_NORMAL) {
                return 0;
            }
            if (DAT_UnitsState.units[unitID].unitType != Units::UT_E_ENGINEER) {
                return 0;
            }
            if (DAT_UnitsState.units[unitID].dying != 0) {
                return 0;
            }
            if (DAT_UnitsState.units[unitID].workplaceBuildingID_1 != buildingID) {
                return 0;
            }
            return DAT_UnitsState.units[unitID].isHeatingOil != 0 ? unitID : 0;
        }

    }
}
}
