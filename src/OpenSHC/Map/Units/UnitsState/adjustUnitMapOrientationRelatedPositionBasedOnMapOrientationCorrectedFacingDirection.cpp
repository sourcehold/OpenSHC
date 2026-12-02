#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005340F0
        void UnitsState::adjustUnitMapOrientationRelatedPositionBasedOnMapOrientationCorrectedFacingDirection(
            int unitID)
        {
            this->units[unitID].orientationRelatedPositionX
                += DAT_UnitPropertiesDefinedData::instance
                       .UnitOrientationRelatedOffset[this->units[unitID].facingDirectionMapOrientationCorrected][0];
            this->units[unitID].orientationRelatedPositionY
                += DAT_UnitPropertiesDefinedData::instance
                       .UnitOrientationRelatedOffset[this->units[unitID].facingDirectionMapOrientationCorrected][1];
        }

    }
}
}
