#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053ECF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053E8D0
        void UnitsState::clearHiddenFlagAndUpdatePosition(int unitID)
        {
            if (this->units[unitID].isHidden != 0) {
                this->units[unitID].isHidden = 0;
                this->commitPendingUnitPosition(unitID);
            }
        }

    }
}
}
