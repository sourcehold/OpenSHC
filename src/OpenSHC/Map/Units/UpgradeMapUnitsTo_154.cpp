#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B9C0
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B5A0
    void Units::UpgradeMapUnitsTo_154()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState == Units::ULS_NORMAL
                && (DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType == Units::UT_S_CATAPULT
                    || DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType == Units::UT_S_TREBUCHET)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stoneAmmunition = 20;
            }
        }
    }

}
}
