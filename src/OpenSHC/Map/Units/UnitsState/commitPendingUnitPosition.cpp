#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053BF30
        // FUNCTION: STRONGHOLDCRUSADER 0x0053BB10
        void UnitsState::commitPendingUnitPosition(int unitID)
        {
            if (this->units[unitID].enteredNextTile) {
                this->units[unitID].tile = this->units[unitID].nextTile;
                this->units[unitID].x = this->units[unitID].mimicCurrentXPosition;
                this->units[unitID].y = this->units[unitID].mimicCurrentYPosition;
            }
            this->setMoveDelayForUnitsOnSameTiles(unitID, this->units[unitID].tile);
        }

    }
}
}
