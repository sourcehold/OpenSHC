#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B760
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B340
    void Units::UpgradeMapUnitsTo_112()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState == Units::ULS_NORMAL) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].buildingID
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
            }
        }
    }

}
}
