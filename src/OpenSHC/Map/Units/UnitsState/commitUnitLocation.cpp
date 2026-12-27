#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053EC40
        // FUNCTION: STRONGHOLDCRUSADER 0x0053E820
        void UnitsState::commitUnitLocation(int unitID)
        {
            this->units[unitID].currentIndexInPathPlan = 0;
            this->units[unitID].movementStatus = 0;
            this->units[unitID].enteredNextTile = FALSE;
            this->units[unitID].movementCooldown = 0;
            this->units[unitID].stepProgress = 8;
            this->units[unitID].isHidden = 1;
            this->setupUnitSharingCurrentTilePosition(unitID);
        }

    }
}
}
