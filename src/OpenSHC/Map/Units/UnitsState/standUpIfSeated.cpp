#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052FFD0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052FBB0
        BOOLEnum UnitsState::standUpIfSeated(int unitID)
        {
            if (this->units[unitID].seated == 0) {
                return FALSE;
            }
            this->units[unitID].substate = 100;
            this->units[unitID].animationCycleNumber = 0;
            return TRUE;
        }

    }
}
}
