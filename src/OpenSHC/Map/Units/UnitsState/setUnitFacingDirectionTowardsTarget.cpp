#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530120
        // FUNCTION: STRONGHOLDCRUSADER 0x0052FD00
        BOOLEnum UnitsState::setUnitFacingDirectionTowardsTarget(int unitID, int targetUnitID)
        {
            if (targetUnitID <= 0) {
                return FALSE;
            }
            DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(
                this->units[unitID].x, this->units[unitID].y, this->units[targetUnitID].x, this->units[targetUnitID].y);
            if (DAT_DirectionAlgorithmState.orientation == OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                return FALSE;
            }
            if (this->units[unitID].facingDirection == DAT_DirectionAlgorithmState.orientation) {
                return FALSE;
            }
            int _clockwiseSteps = DAT_DirectionAlgorithmState.orientation - this->units[unitID].facingDirection;
            if (_clockwiseSteps < 0) {
                _clockwiseSteps += 8;
            }
            int _counterClockwiseSteps = this->units[unitID].facingDirection - DAT_DirectionAlgorithmState.orientation;
            if (_counterClockwiseSteps < 0) {
                _counterClockwiseSteps += 8;
            }
            if (_clockwiseSteps <= _counterClockwiseSteps) {
                ++this->units[unitID].facingDirection;
            } else {
                --this->units[unitID].facingDirection;
            }
            if (this->units[unitID].facingDirection < 0) {
                this->units[unitID].facingDirection += 8;
            }
            if (this->units[unitID].facingDirection >= 8) {
                this->units[unitID].facingDirection -= 8;
            }
            this->units[unitID].facingDirectionMapOrientationCorrected = this->units[unitID].facingDirection;
            this->units[unitID].facingDirectionMapOrientationCorrected -= DAT_TileMapState.mapOrientation;
            if (this->units[unitID].facingDirectionMapOrientationCorrected < 0) {
                this->units[unitID].facingDirectionMapOrientationCorrected += 8;
            }
            return TRUE;
        }

    }
}
}
