#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005303A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052FF80
        BOOLEnum UnitsState::setUnitFacingDirectionBasedOnBuilding(int unitID, int buildingID)
        {
            int previousFacingDirection = this->units[unitID].facingDirection;
            if (buildingID == 0) {
                return FALSE;
            }
            DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(this->units[unitID].x,
                this->units[unitID].y, DAT_BuildingsState.buildings[buildingID].x,
                DAT_BuildingsState.buildings[buildingID].y);
            if (DAT_DirectionAlgorithmState.orientation == OpenSHC::Map::Enums::CD_UNSPECIFIED) {
                return FALSE;
            }
            if (this->units[unitID].facingDirection == DAT_DirectionAlgorithmState.orientation) {
                return FALSE;
            }
            int clockwiseSteps = DAT_DirectionAlgorithmState.orientation - this->units[unitID].facingDirection;
            if (clockwiseSteps < 0) {
                clockwiseSteps += 8;
            }
            int counterClockwiseSteps = this->units[unitID].facingDirection - DAT_DirectionAlgorithmState.orientation;
            if (counterClockwiseSteps < 0) {
                counterClockwiseSteps += 8;
            }
            if (clockwiseSteps <= counterClockwiseSteps) {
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
            return previousFacingDirection != this->units[unitID].facingDirection;
        }

    }
}
}
