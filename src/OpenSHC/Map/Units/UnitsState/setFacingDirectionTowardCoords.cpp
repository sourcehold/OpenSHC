#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005300C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052FCA0
        void UnitsState::setFacingDirectionTowardCoords(int unitID, int x, int y)
        {
            DAT_DirectionAlgorithmState.calculateOrientation(this->units[unitID].x, this->units[unitID].y, x, y);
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
