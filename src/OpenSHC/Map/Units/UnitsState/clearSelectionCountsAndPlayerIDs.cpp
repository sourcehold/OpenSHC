#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537200
        // FUNCTION: STRONGHOLDCRUSADER 0x00536DE0
        void UnitsState::clearSelectionCountsAndPlayerIDs()
        {
            for (int i = 1; i < countof(this->unitCountOfSelection); ++i) {
                this->unitCountOfSelection[i] = 0;
            }
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                this->units[DAT_CurrentUnitSlotID].ifSelectedThenPlayerID = 0;
            }
        }

    }
}
}
