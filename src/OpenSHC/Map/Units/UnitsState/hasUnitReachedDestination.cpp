#include "../UnitsState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00533DC0
        // FUNCTION: STRONGHOLDCRUSADER 0x005339A0
        BOOLEnum UnitsState::hasUnitReachedDestination(int unitID)
        {
            if (this->units[unitID].movementStatus != 0) {
                return FALSE;
            }
            if (this->units[unitID].climbDataID != 0) {
                if (this->units[unitID].requestedDestinationX != this->units[unitID].x) {
                    return FALSE;
                }
                if (this->units[unitID].requestedDestinationY != this->units[unitID].y) {
                    return FALSE;
                }
            }
            return TRUE;
        }

    }
}
}
