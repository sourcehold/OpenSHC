#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0054AB90
        // FUNCTION: STRONGHOLDCRUSADER 0x0054A770
        void UnitsState::resumeMovementIfNoAttackTarget(int unitID)
        {
            if (this->units[unitID].attackedUnitID != 0) {
                return;
            }
            this->resumeMovementAfterInterruption(unitID);
            this->units[unitID].attackedUnitID = 0;
            this->units[unitID].attackedUnitUID = 0;
        }

    }
}
}
