#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530050
        // FUNCTION: STRONGHOLDCRUSADER 0x0052FC30
        void UnitsState::setFacingDirectionTowardUnit(int unitID, int targetUnitID)
        {
            DAT_DirectionAlgorithmState.calculateOrientation(
                this->units[unitID].x, this->units[unitID].y, this->units[targetUnitID].x, this->units[targetUnitID].y);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                return;
            }
            if (this->units[unitID].facingDirection == DAT_DirectionAlgorithmState.orientation) {
                return;
            }
            this->units[unitID].facingDirection = DAT_DirectionAlgorithmState.orientation;
        }

    }
}
}
