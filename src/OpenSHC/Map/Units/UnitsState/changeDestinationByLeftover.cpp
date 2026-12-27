#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534090
        // FUNCTION: STRONGHOLDCRUSADER 0x00533C70
        void UnitsState::changeDestinationByLeftover(int unitID)
        {
            if (this->units[unitID].leftover > 0) {
                this->changeDestinationByAmount(unitID, this->units[unitID].leftover);
            }
        }

    }
}
}
