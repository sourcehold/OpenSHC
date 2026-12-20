#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B610
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B1F0
    void Units::UpgradeMapUnitsTo_117()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState == Units::ULS_NORMAL) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed
                    = (short)DAT_UnitPropertiesDefinedData
                          .UNIT_MOVEMENT_SPEED_ARRAY[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection == 15) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType != Units::UT_A_ASSASSIN) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].ropeClimbProgress = 0;
                }
            }
        }
    }

}
}
