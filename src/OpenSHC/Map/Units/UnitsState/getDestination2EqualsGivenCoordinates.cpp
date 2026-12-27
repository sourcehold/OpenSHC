#include "../UnitsState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00533D40
        // FUNCTION: STRONGHOLDCRUSADER 0x00533920
        BOOLEnum UnitsState::getDestination2EqualsGivenCoordinates(int unitID, int x, int y)
        {
            if (this->units[unitID].requestedDestinationX != x) {
                return TRUE;
            }
            return this->units[unitID].requestedDestinationY != y;
        }

    }
}
}
