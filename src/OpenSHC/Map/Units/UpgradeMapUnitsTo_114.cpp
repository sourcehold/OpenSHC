#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitLogicStateShort.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::UnitLogicState;
    using OpenSHC::Map::Units::UnitLogicStateShort;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B730
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B310
    void Units::UpgradeMapUnitsTo_114()
    {
        DAT_CurrentUnitSlotID = 1;
        for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; ++unitID) {
            DAT_CurrentUnitSlotID += 1;
            if (DAT_UnitsState.units[unitID].logicalState == Units::ULS_NORMAL) {
                DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 0;
            }
        }
    }

}
}
