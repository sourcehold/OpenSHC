#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00535570
        // FUNCTION: STRONGHOLDCRUSADER 0x00535150
        void UnitsState::deselectAllUnitsOneByOne()
        {
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                this->units[DAT_CurrentUnitSlotID].isSelected = 0;
            }
            this->totalUnitsInSelection = 0;
        }

    }
}
}
