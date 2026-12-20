#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B680
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B260
    void Units::UpgradeMapUnitsRefreshMeleeAndBaseHealth()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState == Units::ULS_NORMAL) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].canMelee
                    = (short)DAT_UnitPropertiesDefinedData
                          .UNIT_CAN_MELEE[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementCooldown > 1) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementCooldown = 0;
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].health
                    >= DAT_UnitsState.units[DAT_CurrentUnitSlotID].maxHealth) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].health
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].maxHealth
                        = DAT_UnitPropertiesDefinedData.BASE_HP[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                    int maxHealth = DAT_UnitsState.units[DAT_CurrentUnitSlotID].maxHealth;
                    int percentage
                        = maxHealth == 0 ? 100 : DAT_UnitsState.units[DAT_CurrentUnitSlotID].health * 100 / maxHealth;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].healthPercentage = (short)percentage;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].healthbar = (short)percentage / 10;
                }
            }
        }
    }

}
}
