#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534510
        // FUNCTION: STRONGHOLDCRUSADER 0x005340F0
        void UnitsState::stepMicroPositionAlongFacingDirection(int unitID)
        {
            this->units[unitID].orientationRelatedPositionX
                += DAT_UnitPropertiesDefinedData
                       .UnitOrientationRelatedOffset[this->units[unitID].facingDirectionMapOrientationCorrected][0];
            this->units[unitID].orientationRelatedPositionY
                += DAT_UnitPropertiesDefinedData
                       .UnitOrientationRelatedOffset[this->units[unitID].facingDirectionMapOrientationCorrected][1];
        }

    }
}
}
