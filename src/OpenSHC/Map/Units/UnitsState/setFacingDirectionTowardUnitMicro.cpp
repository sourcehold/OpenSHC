#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530220
        // FUNCTION: STRONGHOLDCRUSADER 0x0052FE00
        void UnitsState::setFacingDirectionTowardUnitMicro(int unitID, int targetUnitID)
        {
            if (targetUnitID <= 0) {
                return;
            }
            DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(this->units[unitID].microXPosition,
                this->units[unitID].microYPosition, this->units[targetUnitID].microXPosition,
                this->units[targetUnitID].microYPosition);
            if (DAT_DirectionAlgorithmState.orientation == 15) {
                return;
            }
            UnitTypeShort _unitType = this->units[unitID].unitType;
            this->units[unitID].orientation = DAT_DirectionAlgorithmState.orientation;
            if (_unitType != OpenSHC::Map::Units::UT_E_KNIGHT) {
                return;
            }
            --this->units[unitID].orientation;
            if (this->units[unitID].orientation < 0) {
                this->units[unitID].orientation += 8;
            }
        }

    }
}
}
