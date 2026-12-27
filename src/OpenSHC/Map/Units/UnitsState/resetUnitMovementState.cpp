#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053EC90
        // FUNCTION: STRONGHOLDCRUSADER 0x0053E870
        void UnitsState::resetUnitMovementState(int unitID)
        {
            int _wasPositionPending = this->units[unitID].isHidden;
            this->units[unitID].currentIndexInPathPlan = 0;
            this->units[unitID].movementStatus = 0;
            this->units[unitID].stepProgress = 8;
            this->units[unitID].isHidden = 0;
            this->units[unitID].enteredNextTile = FALSE;
            this->units[unitID].movementCooldown = 0;
            if (_wasPositionPending != 0) {
                this->commitPendingUnitPosition(unitID);
            }
        }

    }
}
}
