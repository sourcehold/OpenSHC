#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::Unit;
    using OpenSHC::Map::Units::UnitLogicState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053BA00
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B5E0
    void Units::UpgradeMapUnitsTo_155()
    {
        DAT_CurrentUnitSlotID = 1;
        for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; ++unitID) {
            DAT_CurrentUnitSlotID += 1;
            if (DAT_UnitsState.units[unitID].logicalState != Units::ULS_INVISIBLE) {
                DAT_UnitsState.units[unitID].skipLossStatistic = 0;
            }
        }
    }

}
}
