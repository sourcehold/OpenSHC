#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052F4C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052F0A0
        int UnitsState::checkUnitHasPropertyBasedOnUnitType(int unitID, int property)
        {
            return DAT_UnitPropertiesDefinedData.UnitClimbStateFlags[property][this->units[unitID].unitType];
        }

    }
}
}
