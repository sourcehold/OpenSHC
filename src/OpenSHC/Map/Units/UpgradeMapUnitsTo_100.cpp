#include "../Units.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B7A0
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B380
    void Units::UpgradeMapUnitsTo_100()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState == Units::ULS_NORMAL) {
                int buildingID = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
                if (buildingID != 0) {
                    DAT_BuildingsState.buildings[buildingID].unitRefID = (short)DAT_CurrentUnitSlotID;
                    DAT_BuildingsState.buildings[buildingID].unitRefUID
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].uid;
                }
            }
        }
    }

}
}
